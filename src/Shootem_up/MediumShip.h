#pragma once
#include "SpaceShip.h"

class MediumShip :
    public SpaceShip
{
private:
    float targetX;
    float shipSpeed = 200.f;
    bool stop = false;

    float cooldown;
    float stockCooldown = 1.0f;

public:
    void OnInitialize() override;
    void OnUpdate() override;

};

