#pragma once
#include <vector>
#include <string>
#include "Lib2d/Vector2f.h"
#include "Entity.h";

class Window;

struct UiElement
{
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

	HealthBar(int* lifeVariable, Vector2f positionTopLeft, float elementSize);
	void Update() override;
	void Draw(Window* w) override;

	friend class UiManager;
};

class UiManager
{
private:
	UiManager() {}
	static UiManager* instance;

	std::vector<UiElement*>m_Element;
	void Update();
	void DrawUI(Window* w);

public:
	static UiManager* Get();

	void SetHealthBar(int* lifeVariable, Vector2f positionTopLeft, 
		float elementSize, std::string textureLifeFull, std::string textureLifeDamage);


	friend class Application;
};

