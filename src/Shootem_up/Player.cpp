#include "pch.h"
#include "Player.h"
#include "Distortion_engine/InputManager.h"

void Player::OnInitialize()
{
	shipType = ShipType::Player;
	m_LifeAmount = 3;
}

void Player::OnUpdate()
{
	float dt = Info::GetDeltaTime();

	Move();

	if(canShoot == false)
	{
		shootingCooldown -= dt;
		if (shootingCooldown <= 0)
			canShoot = true;
	}

	if (InputManager::Get()->IsKeyDown(Key_enter) && canShoot)
	{
		Shoot(m_SelectedType, shipType, "../../res/Shootem_up/PlayerBullets/PlayerTracker3.png");
		canShoot = false;
		shootingCooldown = stockShootingCooldown;
	}

	if (InputManager::Get()->IsKeyRelease(Key_x))
	{
		if (m_SelectedType == BulletType::Directional)
			m_SelectedType = BulletType::Automatic;
		else
			m_SelectedType = BulletType::Directional;
	}
}

void Player::Move()
{
	Vector2f pos = GetPosition();

	if (InputManager::Get()->IsKeyDown(Key_z))
		SetVelocity({ 0,-m_PlayerSpeed });
	else if (InputManager::Get()->IsKeyDown(Key_q))
		SetVelocity({ -m_PlayerSpeed,0 });
	else if (InputManager::Get()->IsKeyDown(Key_s))
		SetVelocity({ 0,m_PlayerSpeed });
	else if (InputManager::Get()->IsKeyDown(Key_d))
		SetVelocity({ m_PlayerSpeed,0 });
	else
		SetVelocity({ 0,0 });
}
