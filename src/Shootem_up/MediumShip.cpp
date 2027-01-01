#include "pch.h"
#include "MediumShip.h"
#include "EnemyManager.h"

void MediumShip::OnInitialize()
{
	LauncheShip();
};

void MediumShip::OnUpdate()
{
	Vector2f pos = GetPosition();

	if (pos.x <= m_TargetX && stop == false)
	{
		stop = true;
		GoToDirection({ m_TargetX, 0.f }, shipSpeed);
	}
	if (stop)
	{
		cooldown -= Info::GetDeltaTime();
		if (pos.y <= 0)
			GoToDirection({ m_TargetX, WindowWith }, shipSpeed);

		if (pos.y >= WindowHeight)
			GoToDirection({ m_TargetX, 0.f }, shipSpeed);
	}

	if (cooldown < 0)
	{
		Shoot(BulletType::Directional, shipType);
		cooldown = stockCooldown;
	}
}

void MediumShip::LauncheShip()
{
	m_TargetX = Utils::Srand(WindowHeight*0.5f, WindowHeight);
	GoToDirection({ (float)m_TargetX,GetPosition().y }, shipSpeed);
}

void MediumShip::OnDestroy()
{
	EnemyManager::Get()->RemoveShip(this);
}
