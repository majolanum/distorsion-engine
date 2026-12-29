#include "pch.h"
#include "ShootingGame.h"
#include "ShootingScene.h"

void ShootingGame::OnInitialize()
{
	m_SceneManager->AddScene<ShootingScene>("ShootingScene");
	m_SceneManager->ChangeSceneTo("ShootingScene");
}

void ShootingGame::OnUpdate()
{
	if (m_SceneManager->SceneFinished())
		isRuning = false;
}
