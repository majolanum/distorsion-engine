#include "pch.h"
#include "Bullet.h"
#include "SpaceShip.h"

void Bullet::OnUpdate()
{
	
	if (m_BulletType == BulletType::Automatic)
	{
		SetVelocity({ 0,0 });
		GoToPosition(m_TargetShip->GetPosition(), m_BulletSpeed);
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
