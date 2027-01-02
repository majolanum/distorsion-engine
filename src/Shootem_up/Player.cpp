#include "pch.h"
#include "Player.h"
#include "Distortion_engine/InputManager.h"

void Player::OnInitialize()
{
	shipType = ShipType::Player;
	m_LifeAmount = 3;
	UiManager::Get()->SetHealthBar(&m_LifeAmount, { 30,30 }, 50.f, "../../res/Shootem_up/HearthFull.png", "../../res/Shootem_up/HearthDamage.png");
	UiWeapon =UiManager::Get()->AddElement<PlayerWeapon>({ 100.f,WindowHeight - 60.f},{50,40}, "../../res/Shootem_up/PlayerBullets/PlayerBullet3.png");
	UiWeapon->SetPlayer(this);
}

void Player::OnUpdate()
{
	float dt = Info::GetDeltaTime();
	weaponCooldown -= dt;
	Move();
	CheckLimite();

	if (canChangeWeapon == false)
	{
		weaponCooldown -= dt;
		if (weaponCooldown < 0 <= 0)
			canChangeWeapon = true;
	}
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

	if (InputManager::Get()->IsKeyRelease(Key_x) && canChangeWeapon)
	{
		if (m_SelectedType == BulletType::Directional)
			m_SelectedType = BulletType::Automatic;
		else
			m_SelectedType = BulletType::Directional;
		UiWeapon->WeaponChange();
		weaponCooldown = 0.5f;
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

void PlayerWeapon::Initialize()
{

}

void PlayerWeapon::Update()
{
}


void PlayerWeapon::WeaponChange()
{
	switch (m_Player->m_SelectedType)
	{
	case BulletType::Directional:
	{
		ChangeTexturePath("../../res/Shootem_up/PlayerBullets/PlayerBullet3.png");
		SetSize({ 50, 30 });
		break;
	}
	case BulletType::Automatic:
	{
		ChangeTexturePath("../../res/Shootem_up/PlayerBullets/PlayerTracker3.png");
		SetSize({ 40, 40 });
		break;
	}
	}
}