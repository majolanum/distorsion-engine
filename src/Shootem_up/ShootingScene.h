#pragma once
#include "Distortion_engine\Scene.h"

class Player;
class SmallShip;

class ShootingScene : public Scene
{
private:
	Player* m_PLayer = nullptr;
	SmallShip* test = nullptr;
public:
	void OnInitialize() override;
	void OnUpdate() override;
};

