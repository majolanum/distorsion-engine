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
	SpaceShip* m_TargetShip = nullptr;
	SpaceShip* m_Owner = nullptr;

	float automaticLifeDelay = 2.f;

	int animationIndex = 1;
	float animationDelay = 0.3f;
	float stockAnimationDelay = 0.3f;

public:
	BulletType m_BulletType = BulletType::Directional;
	float m_BulletSpeed = 200.f;

	void UpdateBulletTexture(int animationIndex);
	void OnUpdate() override;
	void OnCollide(Entity* collideWith) override;

	void PassedLimite();
	void SetTargetShip(SpaceShip* ship) { m_TargetShip = ship; }
	void SetOwner(SpaceShip* owner) { m_Owner = owner; }
};

