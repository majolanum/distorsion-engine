#pragma once
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

#include <iostream>
#include "Color.h"
#include "Vector2f.h"

class Drawable;

class Window
{
protected:

	SDL_Window* m_MainWindow = nullptr;
	SDL_Renderer* m_Renderer = nullptr;

	Color m_ClearColor = { 0,0,0,0 };

	bool isWindowOpen = false;

public:
	Window() = default;

	Vector2f OpenWindow(const char* windowName, float width, float height, Color clearColor);

	void ClearWindow();

	void Draw(Drawable* d);
	void Present() { SDL_RenderPresent(m_Renderer); };

	SDL_Renderer* GetRenderer() const { return m_Renderer; }
	bool IsWindowOpen() const { return isWindowOpen; }

	~Window();
	friend class Sprite;
	friend class AssetManager;
};

