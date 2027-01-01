#include "pch.h"
#include "BigShip.h"
#include "EnemyManager.h"

void BigShip::OnInitialize()
{
	LauncheShip();
}

void BigShip::OnUpdate()
{
	cooldown -= Info::GetDeltaTime();
	if(cooldown < 0)
	{
		Shoot(BulletType::Automatic, shipType);
		cooldown = stockCooldown;
	}
}

void BigShip::LauncheShip()
{
	GoToDirection({ 0.f, GetPosition().y }, shipSpeed);
}

void BigShip::OnDestroy()
{
	EnemyManager::Get()->RemoveShip(this);
}
