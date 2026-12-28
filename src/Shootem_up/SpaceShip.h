#pragma once
#include "Lib2d/Vector2f.h"
#include "Bullet.h"

class SpaceShip: public Entity
{
protected:
	int m_LifeAmount;

public:
	void Hited(Bullet* bullet);
	void Shoot(BulletType bulletType);
};

