#include "pch.h"
#include "Bullet.h"
#include "SpaceShip.h"

void Bullet::UpdateBulletTexture(int animationIndex)
{
	std::string newPath;
	std::string index = std::to_string(animationIndex);
	switch (m_BulletType)
	{
	case BulletType::Directional:
	{
		switch (m_Owner->shipType)
		{
		case ShipType::Enemy:
			newPath = "../../res/Shootem_up/EnemyBullets/EnemyBullet";break;
		case ShipType::Player:
			newPath = "../../res/Shootem_up/PlayerBullets/PlayerBullet"; break;
		}
		break;
	}
	case BulletType::Automatic:
	{
		switch (m_Owner->shipType)
		{
		case ShipType::Enemy:
			newPath = "../../res/Shootem_up/EnemyBullets/EnemyTracker"; break;
		case ShipType::Player:
			newPath = "../../res/Shootem_up/PlayerBullets/PlayerTracker"; break;
		}
		break;
	}
	}
	newPath += index;
	ChangeTexturePath(newPath + ".png");
}

void Bullet::OnUpdate()
{
	animationDelay -= Info::GetDeltaTime();
	if (animationDelay < 0 && animationIndex <= 3)
	{
		UpdateBulletTexture(animationIndex);
		animationIndex++;
		animationDelay = stockAnimationDelay;
	}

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
