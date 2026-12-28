#pragma once
#include "SpaceShip.h"
#include "Distortion_engine/Entity.h"

class Player : public SpaceShip, public Entity
{
private:
	float m_PlayerSpeed = 10.f;

public:
	void OnInitialize() override;
	void OnUpdate() override;
	void Move();

};

