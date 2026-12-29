#include "pch.h"
#include "SpaceShip.h"
#include "ShootingScene.h"
#include "Bullet.h"
#include "EnemyManager.h"

void SpaceShip::Hitted(Bullet* bullet)
{
	m_LifeAmount -= 1;
	bullet->Destroy();
	if (m_LifeAmount == 0)
		Destroy();
}

void SpaceShip::Shoot(BulletType bulletType, std::string texturePath)
{
	if (bulletType == BulletType::Automatic)
	{		
		Bullet* newBullet = CurrentGame->GetActualScene()->CreateEntity<Bullet>(GetPosition(), {30,30}, texturePath);
		newBullet->m_BulletType = bulletType;
		newBullet->SetOwner(this);
		newBullet->SetTargetShip(EnemyManager::Get()->GetRandomShip());

	}
	if (bulletType == BulletType::Directional)
	{
		Bullet* newBullet = CurrentGame->GetActualScene()->CreateEntity<Bullet>(GetPosition(), { 40,40 }, texturePath);
		newBullet->m_BulletType = bulletType;
		newBullet->SetOwner(this);

		Vector2f target = { ApplicationInfo::GetWindowWidth() ,GetPosition().y };
		newBullet->GoToPosition(target, newBullet->m_BulletSpeed);
	}
}
