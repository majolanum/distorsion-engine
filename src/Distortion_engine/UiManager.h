#pragma once
#include <vector>
#include <string>
#include "Lib2d/Vector2f.h"
#include "Entity.h";

class Window;

struct UiElement : public Sprite
{
private:
	void Draw(Window* w);

public:
	virtual void Initialize() = 0;
	virtual void Update() = 0;

	void SetSize(Vector2f newSize);
	void SetPosition(Vector2f position, float anchorX = 0.5f, float anchorY = 0.5f);
	friend class UiManager;
	friend class HealthBar;
};

struct HealthBarElement :public UiElement
{
	void Initialize() override;
	void Update() override;
};

class HealthBar
{
private:
	int* m_LifeVariable;
	int maxLifeAmount;
	Vector2f m_PositionTopLeft;

	float m_ElementSize;

	std::string m_TextureLifeFull;
	std::string m_TextureLifeDamage;

	std::vector<HealthBarElement*> m_HealthBarElement;

	HealthBar(int* lifeVariable, Vector2f postition, float elementSize);
	void Initialize();
	void Update();
	void Draw(Window* w);

	friend class UiManager;
};

class UiManager
{
private:
	UiManager() {}
	static UiManager* instance;

	std::vector<UiElement*>m_AllElements;
	std::vector < HealthBar*> m_HealthBars;

	void Update();
	void DrawUI(Window* w);

public:
	static UiManager* Get();

	void SetHealthBar(int* lifeVariable, Vector2f position,
		float elementSize, std::string textureLifeFull, std::string textureLifeDamage);

	template<typename T>
	void AddElement(Vector2f position, Vector2f size, std::string texturPath);
	template<typename T>
	T* GetElement();

	friend class Application;
};

template<typename T>
inline void UiManager::AddElement(Vector2f position, Vector2f size, std::string texturPath)
{
	T* newElement = new T();
	static_cast<UiElement*>(newElement)->Initialize();
	static_cast<UiElement*>(newElement)->ChangeTexturePath(texturPath);
	static_cast<UiElement*>(newElement)->SetSize(size);
	static_cast<UiElement*>(newElement)->SetPosition(position);
	m_AllElements.push_back(newElement);
}

template<typename T>
inline T* UiManager::GetElement()
{
	for (UiElement* e : m_AllElements)
	{
		if (T* search = dynamic_cast<T*>(e))
			return search;
	}
	return nullptr;
}
