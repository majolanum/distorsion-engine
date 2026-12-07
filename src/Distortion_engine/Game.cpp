#include "Game.h"
#include "Utils.h"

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

Scene* Game::GetActualScene() const
{
	return m_SceneManager->GetActualScene();
}

void Game::DrawActualGame(Window* w)
{
	m_SceneManager->DrawActualScene(w);
}

void Game::EndGame()
{
	DeletePtr(m_SceneManager);
	DeletePtr(m_SoundManager);
}

Game::~Game()
{
	EndGame();
	m_Name.clear();
}