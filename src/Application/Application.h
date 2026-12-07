#pragma once
#include <SDL3/SDL.h>
#include <vector>

#include "Lib2D/Window.h"
#include "Distortion_engine/Game.h"

class InputManager;
class Timer;

class Application
{
private:
	Window* m_MainWindow = nullptr;
	InputManager* m_ImputeManager = nullptr;
	SDL_Event event;

	std::vector<Game*> m_AllGame;
	Game* m_ActualGame = nullptr;

	Timer* m_FPSTimer = nullptr;

	std::string m_SelecteGame = "Select_Game";

	bool run = false;
	float accDeltaTime = 0.f;
	float m_FixedDeltaTime= 1/60.f; 

	Application() = default;
	static Application* instance;

	void FixedUpdate();

	void GetEvent();
	void InitApplication(const char* windowName, float width, float height, Color clearColor);
	void RunApplication();
	void DrawApplication();
	void EndApplication();
	
	void ChooseGame();
	void ChangeGame(std::string gameName);

public:
	static Application* Get();

	Game* GetActualGame() const { return m_ActualGame; }

	void LauchApp(const char* windowName = "Distortion engine", float width = 1000, float height = 500, Color clearColor = {0,0,0,255});

	template<typename T>
	void AddGame(std::string gameName, std::string gameIconLink);

	friend class SelectGame;
};

template<typename T>
inline void Application::AddGame(std::string gameName, std::string gameIconLink)
{
	T* newGame = new T();
	static_cast<Game*>(newGame)->m_IconLink = gameIconLink;
	static_cast<Game*>(newGame)->m_Name = gameName;

	m_AllGame.push_back(newGame);
}
