#include "pch.h"
#include "ShootingScene.h"
#include "Distortion_engine/InputManager.h"
#include "Player.h"
#include "EnemyManager.h"

void ShootingScene::OnInitialize()
{
	m_PLayer = CreateEntity<Player>({ 10,10 }, { 100,100 }, "../../res/shootem_up/Player.png");
	EnemyManager::Get()->SetScene(this);
	EnemyManager::Get()->CreateNewEnemy(EnemyType::SmallShip, { 100,100 });
	EnemyManager::Get()->CreateNewEnemy(EnemyType::MediumShip, { 200,200 });
	EnemyManager::Get()->CreateNewEnemy(EnemyType::BigShip, { 300,300 });
}

void ShootingScene::OnUpdate()
{
	EnemyManager::Get()->Update();

	if (InputManager::Get()->IsKeyDown(Key_echap))
		m_SceneCompleted = true;
}
