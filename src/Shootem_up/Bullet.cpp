#include "pch.h"
#include "Bullet.h"
#include "SpaceShip.h"

void Bullet::SetBulletTexture()
{
	switch (m_BulletType)
	{
	case BulletType::Directional:
	{
		switch (m_Owner->shipType)
		{
		case ShipType::Enemy:
		{
			ChangeTexturePath("../../res/Shootem_up/PlayerBullets/PlayerBullet3.png"); break;
		}
		case ShipType::Player:
		{
			ChangeTexturePath("../../res/Shootem_up/PlayerBullets/PlayerBullet3.png"); break;
		}
		}
		break;
	}
	case BulletType::Automatic:
	{
		switch (m_Owner->shipType)
		{
		case ShipType::Enemy:
			ChangeTexturePath("../../res/Shootem_up/PlayerBullets/PlayerTracker3.png"); break;

		case ShipType::Player:
			ChangeTexturePath("../../res/Shootem_up/PlayerBullets/PlayerTracker3.png"); break;

		}
		break;
	}
	}
}

void Bullet::OnUpdate()
{
	if (m_BulletType == BulletType::Automatic)
	{
		GoToPosition(m_TargetShip->GetPosition(), m_BulletSpeed);
		automaticLifeDelay -= Info::GetDeltaTime();
		if (automaticLifeDelay < 0)
			Destroy();
	}
	PassedLimite();
}

void Bullet::OnCollide(Entity* collideWith)
{
	if (collideWith == m_Owner) return;
	if (static_cast<SpaceShip*>(collideWith)->shipType == m_Owner->shipType) return;
	static_cast<SpaceShip*>(collideWith)->Hitted(this);
}

void Bullet::PassedLimite()
{
	Vector2f pos = GetPosition();
	if (pos.x < 0 || pos.y < 0)
		Destroy();
	if (pos.x > WindowWith || pos.y > WindowHeight)
		Destroy();
}
