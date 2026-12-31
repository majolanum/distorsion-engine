#include "pch.h"
#include "SmallShip.h"

void SmallShip::OnUpdate()
{
	Vector2f pos = GetPosition();
	Vector2f velocity = GetVelocity();

	if (pos.y <= 0 || pos.y >= WindowHeight)
		SetVelocity({ velocity.x,-velocity.y });
}

void SmallShip::LauncheShip()
{
	SetVelocity({ -100.f,100.f });
}
