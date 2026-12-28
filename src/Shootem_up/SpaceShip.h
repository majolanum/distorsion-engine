#pragma once
#include "Lib2d/Vector2f.h"
#include "Bullet.h"

enum class ShipType
{
	Player = 1,
	Enemy = 2
};

class SpaceShip: public Entity
{
protected:
	int m_LifeAmount;
public:
	ShipType shipType;

	void Hitted(Bullet* bullet);
	void Shoot(BulletType bulletType);
};

