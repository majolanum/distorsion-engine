#include "pch.h"
#include "SmallShip.h"
#include "EnemyManager.h"


void SmallShip::OnUpdate()
{
	Vector2f pos = GetPosition();
	Vector2f velocity = GetVelocity();

	if (pos.y <= 0)
	{
		SetPosition({ pos.x,0.f });
		SetVelocity({ velocity.x, -velocity.y});
	}
	if (pos.y >= WindowHeight)
	{
		SetPosition({ pos.x,WindowHeight },0.5f,1.f);
		SetVelocity({ velocity.x, -velocity.y});
	}
	if (pos.x <= 0)
	{
		SetPosition({ 0.f,pos.y });
		SetVelocity({ -velocity.x, velocity.y });
	}
	if (pos.x >= WindowWith)
	{
		SetPosition({ WindowWith,pos.y });
		SetVelocity({ -velocity.x, velocity.y });
	}
}

void SmallShip::LauncheShip()
{
	SetVelocity({ -100.f,100.f });
}

void SmallShip::OnDestroy()
{
	EnemyManager::Get()->RemoveShip(this);
}
