#include "Application.h"
#include "ApplicationInfo.h"
#include "SelectGame.h"
#include "Lib2d/Debug.h"

#include "Distortion_engine/InputManager.h"
#include "Distortion_engine/Fond.h"
#include "Distortion_engine/UiManager.h"
#include "Distortion_engine/Timer.h"

Application* Application::instance = nullptr;

Application* Application::Get()
{
	if (instance == nullptr)
		instance = new Application;
	return instance;
}

void Application::LauchApp(const char* windowName, float width, float height, Color clearColor)
{
	InitApplication(windowName, width, height, clearColor);
	while (run)
		RunApplication();
	EndApplication();
}

void Application::InitApplication(const char* windowName, float width, float height, Color clearColor)
{
	m_MainWindow = new Window();
	ApplicationInfo::SetWindowSize(m_MainWindow->OpenWindow(windowName, width, height, clearColor));

	m_ImputeManager = InputManager::Get();

	m_ActualGame = nullptr;

	m_FPSTimer = new Timer();
	run = true;

	AddGame<SelectGame>(m_SelecteGame, ApplicationInfo::GetTemplateLink());
}

void Application::RunApplication()
{
	m_FPSTimer->StartTimer();
	m_MainWindow->ClearWindow();

	GetEvent();

	if (run == false)
		return;

	if (m_ActualGame != nullptr)
	{
		FixedUpdate();
		m_ActualGame->Update(ApplicationInfo::GetDeltaTime());
		UiManager::Get()->Update();
		Fond::Get()->Update();

		if (!m_ActualGame->isRuning)
		{
			m_ActualGame->EndGame();
			m_ActualGame = nullptr;
		}
		DrawApplication();
	}
	else
		ChooseGame();

	m_MainWindow->Present();

	ApplicationInfo::SetDeltaTime(m_FPSTimer->EndTimer());
}

void Application::DrawApplication()
{
	Fond::Get()->DrawFond(m_MainWindow);
	if (m_ActualGame != nullptr)
	{
		m_ActualGame->DrawActualGame(m_MainWindow);
	}
	UiManager::Get()->DrawUI(m_MainWindow);
	Debug::Draw(m_MainWindow->GetRenderer());
}


void Application::EndApplication()
{
	for (Game* g : m_AllGame)
	{
		delete g;
	}
	m_AllGame.clear();
	delete m_MainWindow;
}

void Application::FixedUpdate()
{
	accDeltaTime += ApplicationInfo::GetDeltaTime();
	while (accDeltaTime >= m_FixedDeltaTime)
	{
		if (m_ActualGame->GetActualScene())
			m_ActualGame->GetActualScene()->FixedUpdate(m_FixedDeltaTime);
		accDeltaTime -= m_FixedDeltaTime;
	}

}

void Application::GetEvent()
{
	while (SDL_PollEvent(&event))
	{
		m_ImputeManager->Update(event);
	}
	if (m_ImputeManager->IsKeyDown(Key_echap) && dynamic_cast<SelectGame*>(m_ActualGame))
	{
		run = false;
		return;
	}
}

void Application::ChooseGame()
{
	if (m_ActualGame == nullptr)
		ChangeGame(m_SelecteGame);

	if (dynamic_cast<SelectGame*>(m_ActualGame)->SetAllGame(m_AllGame) == false)
		run = false;
}

void Application::ChangeGame(std::string gameName)
{
	for (Game* g : m_AllGame)
	{
		if (g->m_Name == gameName)
		{
			if (m_ActualGame != nullptr)
				m_ActualGame->EndGame();

			m_ActualGame = g;
			m_ActualGame->Initialize();
			ApplicationInfo::ActualGame = m_ActualGame;
			return;
		}
	}
}
