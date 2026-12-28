#pragma once
#include <vector>
#include "Lib2d/Vector2f.h"

class SmallShip;
class MediumShip;
class BigShip;

class ShootingScene;

enum class EnemyType
{
	SmallShip = 1,
	MediumShip = 2,
	BigShip = 3,
};

class EnemyManager
{
private:

	struct EnemysVector
	{
		std::vector<SmallShip*> smallShips;
		std::vector<MediumShip*> mediumShips;
		std::vector<BigShip*> biglShips;
	} enemysVector;

	ShootingScene* m_Scene;

	EnemyManager() {}
	static EnemyManager* instance;

public:
	static EnemyManager* Get();

	void Update();
	void CreateNewEnemy(EnemyType type, Vector2f position);

	void SetScene(ShootingScene* scene) { m_Scene = scene; };
	EnemysVector GetVector() { return enemysVector; }
};

