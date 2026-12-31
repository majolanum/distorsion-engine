#include "pch.h"
#include "ShootingScene.h"
#include "Distortion_engine/InputManager.h"
#include "Player.h"
#include "EnemyManager.h"

void ShootingScene::OnInitialize()
{
	m_PLayer = CreateEntity<Player>({ 10,10 }, { 100,100 }, "../../res/shootem_up/Player.png");
	EnemyManager::Get()->SetScene(this);
	EnemyManager::Get()->SetPlayer(m_PLayer);
	EnemyManager::Get()->CreateNewEnemy(EnemyType::SmallShip, { WindowWith/2,WindowHeight/2});
	//EnemyManager::Get()->CreateNewEnemy(EnemyType::MediumShip, { WindowWith,200.f });
	EnemyManager::Get()->CreateNewEnemy(EnemyType::BigShip, { 500.f,300.f });
}

void ShootingScene::OnUpdate()
{
	EnemyManager::Get()->Update();
	if (InputManager::Get()->IsKeyDown(Key_echap))
		m_SceneCompleted = true;
}
