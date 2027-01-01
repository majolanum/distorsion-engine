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

	float smallShipCooldown = 0.f;
	float stockSmallShipCooldown = 2.f;
	
	float firstYrow = WindowHeight/8.f;
	int actualWave = 0;
	int numberOfWave = 0;
	float waveCooldown = 0.f;
	float stockwaveCooldown = 4.f;

	EnemyManager() {}
	static EnemyManager* instance;

public:
	static EnemyManager* Get();

	void CreateNewEnemy(EnemyType type, Vector2f position);
	void Update();
	void SpawnNextWave(int waveNumber);
	void SetNumberOfWave(int waveNumber) { numberOfWave = waveNumber; }

	void SetPlayer(SpaceShip* player) { m_Player = player; }
	SpaceShip* GetPlayer() const { return m_Player ; }
	
	void SetScene(ShootingScene* scene) { m_Scene = scene; };
	void RemoveShip(SpaceShip* ship);

	int GetNumberEnemy();
	SpaceShip* GetRandomShip();

};

