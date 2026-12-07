#include "Wall.h"
#include "Entity.h"
#include "Lib2D/Debug.h"
#include "Application/ApplicationInfo.h"

void Wall::Repulse(Entity* other)
{
	if (other->m_EntityType == EntityType::Circle)
		CircleRepulse(other);
}

void Wall::CircleRepulse(Entity* other)
{
	Vector2f AB = other->GetPosition() - GetPosition();
	Vector2f normal = AB.GetNormalize();
	float overlap = m_Radius + other->m_Radius - AB.Magnitude();

	float closingSpeed = Vector2f::Dot(other->m_Velocity, normal);

	other->m_Position += normal * (overlap * other->m_Physique.weight);

	Vector2f newBVelocity = normal * (closingSpeed * other->m_Physique.weight);
	other->m_Velocity += newBVelocity;

	float totalRestitutionCoef = (restitutionCoef + other->m_Physique.restitutionCoef) / 2;
	other->m_Velocity += newBVelocity * totalRestitutionCoef;
}

void Wall::SetPosition(Vector2f position, float anchorX, float anchorY)
{
	m_Position.x = position.x + m_Width * anchorX;
	m_Position.y = position.y + m_Height * anchorY;
	
	UpdateCollider(m_Position, m_Width, m_Height);
}

Vector2f Wall::GetPosition(float anchorX, float anchorY)
{
	Vector2f pos = { 0,0 };
	pos.x = m_Position.x + m_Width * anchorX;
	pos.y = m_Position.y + m_Height * anchorX;
	return pos;
}

void Wall::Draw(Window* w)
{
	if (ApplicationInfo::IsDebugDraw)
		Debug::DrawRect(GetPosition(0, 0), GetSize(), Color::Yellow, false);
	if (haveSprite)
		Sprite::Draw(w);
	else
		Debug::DrawRect(m_Position, { m_Width,m_Height }, m_Color, true);
}

void Wall::Destroy()
{
	toDestroy = true;
}
