#include "UiManager.h"
#include "Entity.h"
UiManager* UiManager::instance = nullptr;

UiManager* UiManager::Get()
{
	if (instance == nullptr)
		instance = new UiManager;
	return instance;
}

void UiManager::SetHealthBar(int* lifeVariable, Vector2f positionTopLeft, float elementSize, std::string textureLifeFull, std::string textureLifeDamage)
{
	HealthBar* newHealthBar = new HealthBar(lifeVariable, positionTopLeft, elementSize);
	newHealthBar->m_TextureLifeFull = textureLifeFull;
	newHealthBar->m_TextureLifeDamage = textureLifeDamage;
	newHealthBar->Initialize();
	m_HealthBars.push_back(newHealthBar);
}

void UiManager::Update()
{
	for (UiElement* element : m_AllElements)
		element->Update();

	for (HealthBar* element : m_HealthBars)
		element->Update();
}

void UiManager::DrawUI(Window* w)
{
	for (UiElement* element : m_AllElements)
		element->Draw(w);
	for (HealthBar* element : m_HealthBars)
		element->Draw(w);
}

HealthBar::HealthBar(int* lifeVariable,Vector2f position,float elementSize)
{
	m_LifeVariable = lifeVariable; 
	m_ElementSize = elementSize;
	m_PositionTopLeft = position;
	maxLifeAmount = *m_LifeVariable;
}

void HealthBar::Initialize()
{	
	for (int i = 1; i <= *m_LifeVariable; i++)
	{
		HealthBarElement *newElement = new HealthBarElement();
		Vector2f pos;
		pos.y = m_PositionTopLeft.y;
		pos.x = m_PositionTopLeft.x + (m_ElementSize + 10.f) * i;

		newElement->SetSize({ m_ElementSize,m_ElementSize });
		newElement->SetPosition(pos);

		m_HealthBarElement.push_back(newElement);
	}
}

void HealthBar::Update()
{
	for (int i = 0; i < maxLifeAmount; i++)
	{
		if (i+1 > *m_LifeVariable)
			m_HealthBarElement[i]->ChangeTexturePath(m_TextureLifeDamage);
		else
			m_HealthBarElement[i]->ChangeTexturePath(m_TextureLifeFull);
	}
}

void HealthBar::Draw(Window* w)
{
	for (UiElement* element : m_HealthBarElement)
		element->Draw(w);
}

void UiElement::Draw(Window* w)
{
	Sprite::Draw(w);
}

void UiElement::SetSize(Vector2f newSize)
{
	m_Width = newSize.x;
	m_Height = newSize.y;
}

void UiElement::SetPosition(Vector2f position, float anchorX, float anchorY)
{
	m_Position.x = position.x - m_Width * anchorX;
	m_Position.y = position.y - m_Height * anchorY;
}

void HealthBarElement::Initialize()
{
}

void HealthBarElement::Update()
{
}
