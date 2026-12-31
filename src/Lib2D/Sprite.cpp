#include "Sprite.h"

void Sprite::ChangeTexturePath(std::string newTexturePath)
{
	if(newTexturePath.empty() == false)
		LoadTexture(newTexturePath.c_str());
}

void Sprite::LoadTexture(const char* TexturePath)
{
	if (m_Texture) {
		SDL_DestroyTexture(m_Texture);
		m_Texture = nullptr;
	}

	if (m_Surface) {
		SDL_DestroySurface(m_Surface);
		m_Surface = nullptr;
	}

	m_Surface = IMG_Load(TexturePath);
	if (m_Surface == nullptr)
	{
		std::cout << "erreure de chargement de la surface" << std::endl;
		exit(1);
	}
}

void Sprite::Draw(Window* w)
{
	if (m_Texture == nullptr)
	{
		m_Texture = SDL_CreateTextureFromSurface(w->m_Renderer, m_Surface);
		std::cout << SDL_GetError();
		SDL_DestroySurface(m_Surface); m_Surface = nullptr;
		//SDL_QueryTexture(m_Texture, NULL, NULL, &m_Width, &m_Height);
	}

	SDL_FRect dst = { m_Position.x, m_Position.y, m_Width,m_Height };
	SDL_RenderTexture(w->m_Renderer, m_Texture, NULL, &dst);
}

Sprite::~Sprite()
{
	if (m_Surface)
		SDL_DestroySurface(m_Surface);
	if (m_Texture)
		SDL_DestroyTexture(m_Texture);
}
