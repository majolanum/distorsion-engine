#include "Game.h"

#include "SceneManager.h"
#include "SoundManager.h"

void Game::Initialize()
{
	m_SceneManager = new SceneManager();
	m_SoundManager = new SoundManager();
	OnInitialize();
	isRuning = true;
}

void Game::Update(float deltaTime)
{
	m_SceneManager->UpdateActualScene(deltaTime);
	OnUpdate();
}

void Game::DrawActualGame(Window* w)
{
	m_SceneManager->DrawActualScene(w);
}

void Game::EndGame()
{
	if (m_SceneManager)
		delete m_SceneManager;
	m_SceneManager = nullptr;

	if (m_SoundManager)
		delete m_SoundManager;
	m_SoundManager = nullptr;

}

Game::~Game()
{
	EndGame();
	m_Name.clear();
}