#pragma once
#include "SpaceShip.h"
#include "Distortion_engine/Entity.h"

class Player : public SpaceShip
{
private:
	int m_PlayerSpeed = 300;
	BulletType m_SelectedType = BulletType::Directional;

	bool canShoot = true;
	float shootingCooldown = 1.f;
	float stockShootingCooldown = 1.f;
	
public:
	void OnInitialize() override;
	void OnUpdate() override;
	void Move();

};

