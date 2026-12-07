#include "Scene.h"
#include "InputManager.h"
#include "Entity.h"
#include "Wall.h"
#include "Application/ApplicationInfo.h"

#include <iterator>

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
		{
			auto iterrator = m_AllEntity.begin();
			std::advance(iterrator, entity->zAxis); // avance Iterrator de zAxis
			m_AllEntity.insert(iterrator, entity);
		}
	}
	m_EntityToAdd.clear();
}

void Scene::FixedUpdate(float fixedDeltaTime)
{
	for (Entity* entity : m_AllEntity)
	{
		if (m_Gravity != Vector2f{ 0,0 })
			entity->AddVelocity(m_Gravity);

		if (m_InertieCoef != 0)
		{
			Vector2f velocityLost = entity->GetVelocity() * m_InertieCoef;
			entity->AddVelocity(velocityLost * -1);
		}

		entity->FixedUpdate(fixedDeltaTime);
	}

	//Collide
	DoCollide();
	if (isSceneLimited)
		CheckSceneLimites();
}

void Scene::DoCollide()
{
	for (auto it1 = m_AllEntity.begin(); it1 != m_AllEntity.end(); it1++)
	{
		auto it2 = it1;
		it2++;
		Entity* entity = *it1;

		for (Wall* wall : m_AllWall)
		{
			if (wall->haveRigBody == false) continue;

			if (wall->IsCollide(entity))
				wall->Repulse(entity);
		}

		for (;it2 != m_AllEntity.end();it2++)
		{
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


void Scene::RemoveEntity(Entity* entityToRemove, std::vector<Entity*>& vector)
{
	//Find : cherche dans vector l'élément a enlever
	auto entityIterator = std::find(vector.begin(), vector.end(), entityToRemove);
	vector.erase(entityIterator);
}

void Scene::RemoveEntity(Entity* entityToRemove, std::list<Entity*>& vector)
{
	auto entityIterator = std::find(vector.begin(), vector.end(), entityToRemove);
	vector.erase(entityIterator);
}

void Scene::Draw(Window* w)
{
	for (Wall* wall : m_AllWall)
	{
		wall->Draw(w);
	}

	for (Entity* e : m_AllEntity)
	{
		e->Draw(w);
	}
}

void Scene::CreatWall(Vector2f topLeft, Vector2f size, std::string texturPath, Color color, float restitutionCoef)
{
	Wall* newWall = new Wall();
	if (texturPath.empty() == false)
	{
		newWall->LoadTexture(texturPath.c_str());
		newWall->haveSprite = true;
	}
	newWall->SetPosition(topLeft);
	newWall->SetSize(size);
	newWall->m_Color = color;
	newWall->restitutionCoef = restitutionCoef;
	newWall->m_ColliderType = ColliderType::Rectangle;

	m_AllWall.push_back(newWall);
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
	Vector2f deltaA = -1.f * normal * closingSpeed;
	entity->AddVelocity(deltaA * 2);
}