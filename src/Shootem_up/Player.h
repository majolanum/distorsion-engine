#pragma once
#include "SpaceShip.h"
#include "Distortion_engine/Entity.h"
#include "Distortion_engine/UiManager.h"

class Player;

class PlayerWeapon : public UiElement
{
	Player* m_Player;
	Entity* weapon;

	void Initialize() override;
	void Update() override;
public:
	void SetPlayer(Player* player) { m_Player = player; }
	void WeaponChange();
};

class Player : public SpaceShip
{
private:
	float m_PlayerSpeed = 400.f;
	BulletType m_SelectedType = BulletType::Directional;
	PlayerWeapon* UiWeapon;

	bool canShoot = true;
	float shootingCooldown = 1.f;
	float stockShootingCooldown = 1.f;

	bool canChangeWeapon = true;
	float weaponCooldown = 0.5f;
	
public:
	void OnInitialize() override;
	void OnUpdate() override;
	void Move();
	void CheckLimite();
	friend class PlayerWeapon;
};

