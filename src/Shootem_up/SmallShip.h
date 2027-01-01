#pragma once
#include "SpaceShip.h"

class SmallShip : public SpaceShip
{
    void OnInitialize()  override { LauncheShip(); }
    void OnUpdate() override;
    void LauncheShip();
    void OnDestroy() override;

};

