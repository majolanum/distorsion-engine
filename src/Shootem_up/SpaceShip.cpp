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

void SpaceShip::Shoot(BulletType bulletType, ShipType shooterType)
{
	std::string texturePath = Info::GetTemplateLink();

	if (bulletType == BulletType::Automatic)
	{
		Bullet* newBullet = CurrentGame->GetActualScene()->CreateEntity<Bullet>(GetPosition(), { 30,30 }, texturePath);
		newBullet->m_BulletType = bulletType;
		newBullet->SetOwner(this);

		if (shooterType == ShipType::Player)
			newBullet->SetTargetShip(EnemyManager::Get()->GetRandomShip());
		else
			newBullet->SetTargetShip(EnemyManager::Get()->GetPlayer());
		newBullet->UpdateBulletTexture(1);
		newBullet->SetPosition(GetPosition());
	}

	if (bulletType == BulletType::Directional)
	{
		Bullet* newBullet = CurrentGame->GetActualScene()->CreateEntity<Bullet>(GetPosition(), { 40,20 }, texturePath);
		newBullet->m_BulletType = bulletType;
		newBullet->SetOwner(this);	
		Vector2f target;

		if (shooterType == ShipType::Player)
			target = { WindowWith,GetPosition().y };
		else
			target = { 0.f,GetPosition().y };

		newBullet->GoToPosition(target, newBullet->m_BulletSpeed*2);
s		newBullet->UpdateBulletTexture(1);
		newBullet->SetPosition(GetPosition());
	}
}
