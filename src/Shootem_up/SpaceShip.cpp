#include "SpaceShip.h"
#include "ShootingScene.h"
#include "Bullet.h"
#include "Application/ApplicationInfo.h"
#include "ShootingGame.h"

void SpaceShip::Hited(Bullet* bullet)
{
}

void SpaceShip::Shoot(BulletType bulletType)
{
	if (bulletType == BulletType::Automatic)
	{
		Bullet* newBullet = ApplicationInfo::ActualGame->GetActualScene()->NewEntity<Bullet>({ 200,200 }, { 20,20 }, ApplicationInfo::GetTemplateLink());
		newBullet->m_BulletType = bulletType;
	}
	if (bulletType == BulletType::Directional)
	{
		Bullet* newBullet = ApplicationInfo::ActualGame->GetActualScene()->NewEntity<Bullet>(GetPosition(), { 20,20 }, ApplicationInfo::GetTemplateLink());
		newBullet->m_BulletType = bulletType;
		Vector2f target = { ApplicationInfo::GetWindowWidth() ,GetPosition().y };
		newBullet->GoToPosition(target, newBullet->m_BulletSpeed);
	}
}
