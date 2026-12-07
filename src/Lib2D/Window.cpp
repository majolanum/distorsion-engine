#include "Window.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include "Drawable.h"

Vector2f Window::OpenWindow(const char* windowName, float width, float height, Color clearColor)
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		std::cout << "SDL_Init error : " << SDL_GetError() << std::endl;
		exit(1);
	}

	m_MainWindow = SDL_CreateWindow(windowName, width, height, 0);
	if (m_MainWindow == NULL)
	{
		std::cout << "Erreur lors de la creation de la fenêtre" << std::endl;
		std::cout << "code de l erreur :" << SDL_GetError() << std::endl;
		exit(1);
	}

	m_Renderer = SDL_CreateRenderer(m_MainWindow, "");
	if (m_Renderer == NULL)
	{
		std::cout << "Erreur lors de la creation du renderer" << std::endl;
		std::cout << "code de l erreur :" << SDL_GetError() << std::endl;
		exit(1);
	}

	bool VSyncActived = SDL_SetRenderVSync(m_Renderer, 0);
	if (VSyncActived == false)
	{
		std::cout << "Erreur lors de la VSync" << std::endl;
		std::cout << "code de l erreur :" << SDL_GetError() << std::endl;
		exit(1);
	}

	m_ClearColor = clearColor;
	isWindowOpen = true;
	return { width, height };
}

void Window::ClearWindow()
{
	SDL_SetRenderDrawColor(m_Renderer, m_ClearColor.r, m_ClearColor.g, m_ClearColor.b, m_ClearColor.a);
	SDL_RenderClear(m_Renderer);
}

void Window::Draw(Drawable* d)
{
	d->Draw(this);
}

Window::~Window()
{
	SDL_DestroyRenderer(m_Renderer);
	SDL_DestroyWindow(m_MainWindow);

	m_Renderer = nullptr;
	m_MainWindow = nullptr;
	isWindowOpen = false;

	SDL_Quit();
}
