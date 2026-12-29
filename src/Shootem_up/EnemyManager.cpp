#include "pch.h"
#include "EnemyManager.h"
#include "SmallShip.h"
#include "MediumShip.h"
#include "BigShip.h"
#include "ShootingScene.h"

EnemyManager* EnemyManager::instance = nullptr;

EnemyManager* EnemyManager::Get()
{
	if (instance == nullptr)
		instance = new EnemyManager();
	return instance;
}

void EnemyManager::Update()
{
}

void EnemyManager::CreateNewEnemy(EnemyType type, Vector2f position)
{
	switch (type)
	{
	case EnemyType::SmallShip:
	{
		SmallShip* newShip = m_Scene->CreateEntity<SmallShip>(position, { 50,50 }, "../../res/Shootem_up/SmallEnemy.png");
		newShip->AddLifePoint(3);
		enemysVector.smallShips.push_back(newShip);
	}
	case EnemyType::MediumShip:
	{

	}
	case EnemyType::BigShip:
	{
	}

	}

}
