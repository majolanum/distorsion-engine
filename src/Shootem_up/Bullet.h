#pragma once
#include "Distortion_engine\Entity.h"

enum class BulletType
{
	Directional = 1,
	Automatic = 2,
};

class SpaceShip;

class Bullet : public Entity
{
private:
	SpaceShip* m_TargetShip;

public:
	BulletType m_BulletType;
	float m_BulletSpeed = 200.f;

	void OnUpdate();
	void PassedLimite();
	void SetTargetShip(SpaceShip* ship) { m_TargetShip = ship; }
};

