#pragma once
#include <vector>
#include <string>
#include "Lib2d/Vector2f.h"
#include "Entity.h";

class Window;

struct UiElement
{
	std::string saveTexturPath;
protected:
	virtual void Initialize(Vector2f position) = 0;
	virtual void Update() = 0;
	virtual void Draw(Window* w) = 0;
	friend class UiManager;
};

class HealthBar : public UiElement
{
private:
	int* m_LifeVariable;
	int maxLifeAmount;
	Vector2f m_PositionTopLeft;

	float m_ElementSize;

	std::string m_TextureLifeFull;
	std::string m_TextureLifeDamage;

	std::vector<Entity*> m_HealthBarElement;

	HealthBar(int* lifeVariable,float elementSize);
	void Initialize(Vector2f position) override;
	void Update() override;
	void Draw(Window* w) override;

	friend class UiManager;
};

class UiManager
{
private:
	UiManager() {}
	static UiManager* instance;

	std::vector<UiElement*>m_AllElements;
	void Update();
	void DrawUI(Window* w);

public:
	static UiManager* Get();

	void SetHealthBar(int* lifeVariable, Vector2f position, 
		float elementSize, std::string textureLifeFull, std::string textureLifeDamage);
	
	template<typename T>
	void AddElement(Vector2f position,std::string texturPath);
	template<typename T>
	T* GetElement();

	friend class Application;
};

template<typename T>
inline void UiManager::AddElement(Vector2f position, std::string texturPath)
{
	T* newElement = new T();
	static_cast<UiElement*>(newElement)->Initialize(position);
	static_cast<UiElement*>(newElement)->saveTexturPath = texturPath;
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
