#include "pch.h"
#include "Player.h"
#include "Distortion_engine/InputManager.h"
#include "Distortion_engine/UiManager.h"

void Player::OnInitialize()
{
	shipType = ShipType::Player;
	m_LifeAmount = 3;
	UiManager::Get()->SetHealthBar(&m_LifeAmount, { 30,30 }, 50.f, "../../res/Shootem_up/HearthFull.png", "../../res/Shootem_up/HearthDamage.png");
}

void Player::OnUpdate()
{
	float dt = Info::GetDeltaTime();

	Move();
	CheckLimite();

	if (canShoot == false)
	{
		shootingCooldown -= dt;
		if (shootingCooldown <= 0)
			canShoot = true;
	}

	if (InputManager::Get()->IsKeyDown(Key_enter) && canShoot)
	{
		Shoot(m_SelectedType, shipType);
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
		SetVelocity({ 0.f,-m_PlayerSpeed });
	else if (InputManager::Get()->IsKeyDown(Key_q))
		SetVelocity({ -m_PlayerSpeed,0.f });
	else if (InputManager::Get()->IsKeyDown(Key_s))
		SetVelocity({ 0.f,m_PlayerSpeed });
	else if (InputManager::Get()->IsKeyDown(Key_d))
		SetVelocity({ m_PlayerSpeed,0.f });
	else
		SetVelocity({ 0,0 });
}

void Player::CheckLimite()
{
	Vector2f pos = GetPosition();
		SetPosition({ pos});
	if (pos.x < 0)
		SetPosition({ 0.f,pos.y });
	if (pos.x > WindowWith)
		SetPosition({ WindowWith,pos.y });
	if (pos.y < 0)
		SetPosition({ pos.x,0.f });
	if (pos.y > WindowHeight)
		SetPosition({ pos.x,WindowHeight });
}
