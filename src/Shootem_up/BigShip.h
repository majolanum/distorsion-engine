#pragma once
#include "SpaceShip.h"

class BigShip : public SpaceShip
{
private:
	float shipSpeed = 200.f;

	float cooldown;
	float stockCooldown = 1.0f;

public:
	void OnInitialize() override;
	void OnUpdate() override;

};

