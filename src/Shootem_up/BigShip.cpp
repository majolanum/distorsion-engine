#include "pch.h"
#include "BigShip.h"

void BigShip::OnInitialize()
{
}

void BigShip::OnUpdate()
{
	cooldown -= Info::GetDeltaTime();
	if(cooldown < 0)
	{
		Shoot(BulletType::Automatic, shipType, "../../res/Shootem_up/PlayerBullets/PlayerTracker3.png");
		cooldown = stockCooldown;
	}
}
