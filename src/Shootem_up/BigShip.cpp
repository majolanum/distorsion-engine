#include "pch.h"
#include "BigShip.h"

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
