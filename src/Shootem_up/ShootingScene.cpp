#include "ShootingScene.h"
#include "Player.h"
#include "Distortion_engine/InputManager.h"

void ShootingScene::OnInitialize()
{
	m_PLayer = NewEntity<Player>({ 10,10 }, { 100,100 }, "../../res/shootem_up/Player.png");
}

void ShootingScene::OnUpdate()
{
	if (InputManager::Get()->IsKeyDown(Key_echap))
		m_SceneCompleted = true;
}
