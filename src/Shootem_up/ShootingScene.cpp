#include "pch.h"
#include "ShootingScene.h"
#include "Distortion_engine/InputManager.h"
#include "Distortion_engine/Fond.h"
#include "Player.h"
#include "EnemyManager.h"

void ShootingScene::OnInitialize()
{
	m_PLayer = CreateEntity<Player>({ 10,10 }, { 100,100 }, "../../res/Shootem_up/Player.png");
	EnemyManager::Get()->SetScene(this);
	EnemyManager::Get()->SetPlayer(m_PLayer);
	EnemyManager::Get()->SetNumberOfWave(3);//Utils::FileManager::Get()->GetNumberOfLine("../../res/Shootem_up/Level1.txt"));
	Fond::Get()->AddLayer("../../res/Shootem_up/Background.png", 30.f);
}

void ShootingScene::OnUpdate()
{
	EnemyManager::Get()->Update();
	if (InputManager::Get()->IsKeyDown(Key_echap))
		m_SceneCompleted = true;
}
