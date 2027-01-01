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

void EnemyManager::CreateNewEnemy(EnemyType type, Vector2f position)
{
	switch (type)
	{
	case EnemyType::SmallShip:
	{
		SmallShip* newShip = m_Scene->CreateEntity<SmallShip>(position, { 50,50 }, "../../res/Shootem_up/SmallEnemy.png");
		newShip->AddLifePoint(1);
		enemysVector.smallShips.push_back(newShip);
		break;
	}
	case EnemyType::MediumShip:
	{
		MediumShip* newShip = m_Scene->CreateEntity<MediumShip>(position, { 100,100 }, "../../res/Shootem_up/MediumEnemy.png");
		newShip->AddLifePoint(2);
		enemysVector.mediumShips.push_back(newShip);
		break;
	}
	case EnemyType::BigShip:
	{
		BigShip* newShip = m_Scene->CreateEntity<BigShip>(position, { 120,120 }, "../../res/Shootem_up/BigEnemy.png");
		newShip->AddLifePoint(3);
		enemysVector.bigShips.push_back(newShip);
		break;
	}

	}

}

void EnemyManager::Update()
{
	smallShipCooldown -= Info::GetDeltaTime();
	waveCooldown -= Info::GetDeltaTime();
	if (smallShipCooldown < 0)
	{
		for (SpaceShip* ship : enemysVector.smallShips)
			ship->Shoot(BulletType::Directional, ShipType::Enemy);
		smallShipCooldown = stockSmallShipCooldown;
	}

	if (actualWave < numberOfWave && waveCooldown < 0 && GetNumberEnemy() < 10)
	{
		SpawnNextWave(actualWave);
		actualWave++;
		waveCooldown = stockwaveCooldown;
	}
}

void EnemyManager::SpawnNextWave(int waveNumber)
{
	std::string wave = Utils::FileManager::Get()->Read(waveNumber, "../../res/Shootem_up/Level1.txt");

	for (int i = 0; i < wave.size(); i++)
	{
		std::cout << wave[i];
		switch (wave[i])
		{
		case 'X': { CreateNewEnemy(EnemyType::SmallShip, { WindowWith,firstYrow * (i + 1) }); break; }
		case 'Y': { CreateNewEnemy(EnemyType::MediumShip, { WindowWith,firstYrow * (i + 1) }); break; }
		case 'I': { CreateNewEnemy(EnemyType::BigShip, { WindowWith,firstYrow * (i + 1) }); break; }
		}
	}
}

void EnemyManager::RemoveShip(SpaceShip* ship)
{
	if (dynamic_cast<SmallShip*>(ship))
	{
		auto It = std::find(enemysVector.smallShips.begin(), enemysVector.smallShips.end(), ship);
		enemysVector.smallShips.erase(It);
	}
	if (dynamic_cast<MediumShip*>(ship))
	{
		auto It = std::find(enemysVector.mediumShips.begin(), enemysVector.mediumShips.end(), ship);
		enemysVector.mediumShips.erase(It);
	}
	if (dynamic_cast<BigShip*>(ship))
	{
		auto It = std::find(enemysVector.bigShips.begin(), enemysVector.bigShips.end(), ship);
		enemysVector.bigShips.erase(It);
	}


}

int EnemyManager::GetNumberEnemy()
{
	return enemysVector.smallShips.size() + enemysVector.mediumShips.size() + enemysVector.bigShips.size();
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
