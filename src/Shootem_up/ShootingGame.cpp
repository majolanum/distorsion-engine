#include "pch.h"
#include "ShootingGame.h"
#include "ShootingScene.h"
#include "Distortion_engine/InputManager.h"

void ShootingGame::OnInitialize()
{
	m_SceneManager->AddScene<ShootingScene>("ShootingScene");
	m_SceneManager->ChangeSceneTo("ShootingScene");
}

void ShootingGame::OnUpdate()
{
	if (m_SceneManager->SceneFinished())
		isRuning = false;
	if (InputManager::Get()->IsKeyDown(Key_b))
		Info::IsDebugDraw = !Info::IsDebugDraw;
}
