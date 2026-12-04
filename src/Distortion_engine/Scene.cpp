#include "Scene.h"
#include "InputManager.h"
#include "Entity.h"

Scene::Scene(std::string sceneName) : m_SceneName(sceneName)
{
	m_AllEntity.clear();
	m_EntityToDestroy.clear();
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
		entity->AddVelocity(m_Gravity);

		Vector2f velocityLost = entity->GetVelocity() * m_InertieCoef;
		entity->AddVelocity(velocityLost * -1);

		entity->Update(fixedDeltaTime);
	}

	//Collide
	DoCollide();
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