#include "Scene.h"
#include "InputManager.h"
#include "Entity.h"
#include "Application/ApplicationInfo.h"

Scene::Scene(std::string sceneName) : m_SceneName(sceneName)
{
	m_AllEntity.clear();
	m_EntityToDestroy.clear();
}

void Scene::CheckSceneLimites()
{
	for (Entity* entity : m_AllEntity)
		for (SceneLimite& sceneLimite : m_SceneLimites)
			sceneLimite.TryCollide(entity);
}

void Scene::Update(float DeltaTime)
{
	//Update
	for (Entity* entity : m_AllEntity)
	{
		entity->OnUpdate();

		if (entity->toDestroy)
		{
			RemoveEntity(entity, m_AllEntity);
			m_EntityToDestroy.push_back(entity);
		}
	}

	//Destroy
	for (Entity* entity : m_EntityToDestroy)
	{
		entity->OnDestroy();
		delete entity;
	}
	m_EntityToDestroy.clear();

	for (Entity* entity : m_EntityToAdd)
	{
		if (entity->zAxis == -1)
			m_AllEntity.push_back(entity);
		else
			m_AllEntity.emplace(m_AllEntity.begin() + entity->zAxis, entity);
	}
	m_EntityToAdd.clear();
}

void Scene::FixedUpdate(float fixedDeltaTime)
{
	for (Entity* entity : m_AllEntity)
	{
		if(m_Gravity != Vector2f{0,0})
		entity->AddVelocity(m_Gravity);

		if (m_InertieCoef != 0)
		{
			Vector2f velocityLost = entity->GetVelocity() * m_InertieCoef;
			entity->AddVelocity(velocityLost * -1);
		}

		entity->Update(fixedDeltaTime);
	}

	//Collide
	DoCollide();
	if(isSceneLimited)
		CheckSceneLimites();
}

void Scene::DoCollide()
{
	for (auto it1 = m_AllEntity.begin(); it1 != m_AllEntity.end(); it1++)
	{
		auto it2 = it1;
		it2++;

		for (;it2 != m_AllEntity.end();it2++)
		{
			Entity* entity = *it1;
			Entity* otherEntity = *it2;

			if (entity->toDestroy || otherEntity->toDestroy)
				continue;

			if (entity->CanCollide == false || otherEntity->CanCollide == false)
				continue;

			if (entity->IsCollide(otherEntity) == false)
				continue;

			if (entity->m_Physique.haveRigBody && otherEntity->m_Physique.haveRigBody)
				entity->m_Physique.Repulse(otherEntity);

			entity->OnCollide(otherEntity);
			otherEntity->OnCollide(entity);
		}
	}
}

bool Scene::IsInside(Entity* entity)
{
	Vector2f mousPos = InputManager::Get()->GetMousePosition();
	Vector2f entityPos = entity->m_Position;
	float entityWidth = entity->m_Width;
	float entityHeight = entity->m_Height;

	if (entityPos.x < mousPos.x &&
		entityPos.y < mousPos.y &&
		entityPos.x + entityWidth > mousPos.x &&
		entityPos.y + entityHeight > mousPos.y)
		return true;
	else
		return false;
}

void Scene::RemoveEntity(Entity* entityToRemove, std::vector<Entity*>& vector)
{
	int size = vector.size() - 1;

	for (int i = size; i >= 0; i--)
	{
		if (vector[i] == entityToRemove)
		{
			vector.erase(vector.begin() + i);
		}
	}
}

void Scene::Draw(Window* w)
{
	for (Entity* e : m_AllEntity)
	{
		e->Draw(w);
	}
}

void Scene::SetIsSceneLimited(bool newState)
{
	isSceneLimited = newState;
	if (isSceneLimited)
	{
		m_SceneLimites.push_back({ { 0, 0 }, {0, -1} }); //TOP		
		m_SceneLimites.push_back({ { 0, 0 }, { -1, 0 } });//LEFT
		m_SceneLimites.push_back({ {0.f, ApplicationInfo::GetWindowHeight() }, { 0, 1 } });//BOTTOM
		m_SceneLimites.push_back({ { ApplicationInfo::GetWindowWidth(), 0.f }, { 1, 0  } }); //RIGHT
	}
	else
		if (m_SceneLimites.size() != 0)
			m_SceneLimites.clear();

}

Scene::~Scene()
{
	for (Entity* e : m_AllEntity)
	{
		e->OnDestroy();
		delete e;
	}
	m_AllEntity.clear();
	if (!m_EntityToDestroy.empty())
	{
		for (Entity* e : m_EntityToDestroy)
		{
			e->OnDestroy();
			delete e;
		}
	}
	m_EntityToDestroy.clear();
}

void Scene::SceneLimite::TryCollide(Entity* entity)
{
	//Detect
	Vector2f AB = point - entity->GetPosition();
	
	float distance = Vector2f::Dot(AB, normal);
	float overlap = entity->m_Radius - distance;
	if (overlap < 0)
		return;

	//Correction
	Vector2f overlapCorrection = (normal * -1) * overlap;
	entity->m_Position += overlapCorrection;

	float closingSpeed = Vector2f::Dot(entity->GetVelocity(), normal);
	Vector2f deltaA = (normal * -1) * closingSpeed;
	entity->AddVelocity(deltaA);
}
