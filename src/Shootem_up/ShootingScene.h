#pragma once
#include "Distortion_engine\Scene.h"

class Player;

class ShootingScene : public Scene
{
private:
	Player* m_PLayer;

public:
	void OnInitialize() override;
	void OnUpdate() override;
};

