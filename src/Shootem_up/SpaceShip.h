#pragma once
#include "Distortion_engine/Entity.h"

class Bullet;

class SpaceShip 
{
protected:
	int m_LifeAmount;

public:
	void Hited(Bullet* bullet);
	void Shoot(int bulletType);
};

