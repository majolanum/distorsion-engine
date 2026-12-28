#include "Bullet.h"
#include "SpaceShip.h"
#include "Application/ApplicationInfo.h"

void Bullet::OnUpdate()
{
	if (m_BulletType == BulletType::Automatic)
	{
		GoToPosition(m_TargetShip->GetPosition(), m_BulletSpeed);
	}
	PassedLimite();
}

void Bullet::PassedLimite()
{
	Vector2f pos = GetPosition();
	if (pos.x < 0 || pos.y < 0)
		Destroy();
	if (pos.x > ApplicationInfo::GetWindowWidth() || pos.y > ApplicationInfo::GetWindowHeight())
		Destroy();
}
