#pragma once
#include "Bullet.h"

enum class ShipType
{
	Player = 1,
	Enemy = 2
};

class SpaceShip: public Entity
{
protected:
	int m_LifeAmount = 3;

	
public:
	ShipType shipType = ShipType::Enemy;

	void Hitted(Bullet* bullet);
	void Shoot(BulletType bulletType, ShipType shooterType, std::string texturePath);

	void AddLifePoint(int amount) { m_LifeAmount += amount; }
	int GetLifePoint() const { return m_LifeAmount; }
};

