#include "pch.h"
#include "MediumShip.h"

void MediumShip::OnInitialize()
{
	targetX = Utils::Srand(0, WindowHeight);
	Vector2f pos = GetPosition();
	GoToDirection({ (float)targetX,GetPosition().y }, shipSpeed);
};

void MediumShip::OnUpdate()
{
	Vector2f pos = GetPosition();
	
	if (pos.x <= targetX && stop == false)
	{
		stop = true;
		GoToDirection({ targetX, 0.f }, shipSpeed);
	}
	if (stop)
	{
		cooldown -= Info::GetDeltaTime();
		if (pos.y <= 0)
			GoToDirection({ targetX, WindowWith }, shipSpeed);

		if (pos.y >= WindowHeight)
			GoToDirection({ targetX, 0.f }, shipSpeed);
	}

	if (cooldown < 0)
	{
		Shoot(BulletType::Directional, shipType ,"../../res/Shootem_up/PlayerBullets/PlayerBullet3.png");
		cooldown = stockCooldown;
	}
}
