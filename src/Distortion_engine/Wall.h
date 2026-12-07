#pragma once
#include "Lib2D/Sprite.h"
#include "Lib2D/Collider.h"
#include "Lib2D/Color.h"

class Entity;

class Wall : public Sprite, public Collider
{
private:
	bool toDestroy = false;
	bool haveRigBody = true;
	float restitutionCoef = 1;

	bool haveSprite = false;
	Color m_Color = Color::White;

	void Repulse(Entity* other);
	void CircleRepulse(Entity* other);

	void Draw(Window*) override;

public:
	void SetSize(Vector2f newSize) { m_Width = newSize.x, m_Height = newSize.y; }
	void SetRigBody(bool newState) { haveRigBody = newState; }
	void SetRestitutionCoef(float newCoef) { restitutionCoef = newCoef; }

	void SetPosition(Vector2f position, float anchorX = 0.5f, float anchorY = 0.5f);
	Vector2f GetPosition(float anchorX = 0.5f, float anchorY = 0.5f);

	void Destroy();
	friend class Scene;
};

