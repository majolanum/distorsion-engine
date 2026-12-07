#pragma once
#include <string>
#include "SceneManager.h"
#include "SoundManager.h"

class Window;

class Game
{
private:
	std::string m_Name;
	std::string m_IconLink;

	void Initialize();
	void Update(float deltaTime);
	void DrawActualGame(Window* w);
	void EndGame();

protected:
	Game() = default;
	bool isRuning = true;
	SceneManager* m_SceneManager = nullptr;
	SoundManager* m_SoundManager = nullptr;

	virtual void OnInitialize() {}
	virtual void OnUpdate() {}

	~Game();

public:
	Scene* GetActualScene()const;

	friend class Application;
	friend class SelectGame;
};

