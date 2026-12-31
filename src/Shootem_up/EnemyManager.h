#pragma once

class SmallShip;
class MediumShip;
class BigShip;
class SpaceShip;
class Player;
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
		std::vector<BigShip*> bigShips;
	} enemysVector;

	ShootingScene* m_Scene = nullptr;
	SpaceShip* m_Player;

	float smallShipCooldown;
	float stockSmallShipCooldown = 2.f;

	EnemyManager() {}
	static EnemyManager* instance;

public:
	static EnemyManager* Get();

	void CreateNewEnemy(EnemyType type, Vector2f position);
	void Update();

	void SetPlayer(SpaceShip* player) { m_Player = player; }
	SpaceShip* GetPlayer() const { return m_Player ; }
	
	void SetScene(ShootingScene* scene) { m_Scene = scene; };
	EnemysVector GetVector() { return enemysVector; }
	SpaceShip* GetRandomShip();
};

