#include "pch.h"
#include "EnemyManager.h"
#include "ShootingScene.h"

#include "SmallShip.h"
#include "MediumShip.h"
#include "BigShip.h"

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

SpaceShip* EnemyManager::GetRandomShip()
{
	int enemyType;
	bool inChoose = true;
	do
	{
		enemyType = Utils::Srand(1, 3);
		switch (enemyType)
		{
		case 1:	if (enemysVector.smallShips.empty()) continue; break;
		case 2: if (enemysVector.mediumShips.empty()) continue; break;
		case 3:	if (enemysVector.bigShips.empty()) continue; break;
		}

		inChoose = false;
	} while (inChoose);

	switch (enemyType)
	{
	case 1:
	{
		int size = enemysVector.smallShips.size() - 1;
		int i = Utils::Srand(0, size);
		return static_cast<SpaceShip*>(enemysVector.smallShips[i]);
	}
	case 2:
	{
		int size = enemysVector.mediumShips.size() - 1;
		int i = Utils::Srand(0, size);
		return static_cast<SpaceShip*>(enemysVector.mediumShips[i]);
	}
	case 3:
	{

		int size = enemysVector.bigShips.size() - 1;
		int i = Utils::Srand(0, size);
		return static_cast<SpaceShip*>(enemysVector.bigShips[i]);
	}
	}
}
