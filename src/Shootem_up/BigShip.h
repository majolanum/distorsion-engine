#pragma once
#include "SpaceShip.h"

class BigShip : public SpaceShip
{
private:
	float shipSpeed = 10.f;

	float cooldown;
	float stockCooldown = 3.0f;

public:
	void OnInitialize() override;
	void OnUpdate() override;
	void LauncheShip();
	void OnDestroy() override;

};

