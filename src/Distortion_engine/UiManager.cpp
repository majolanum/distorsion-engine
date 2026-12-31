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
	m_Element.push_back(newHealthBar);
}

void UiManager::Update()
{
	for (UiElement* element : m_Element)
		element->Update();
}

void UiManager::DrawUI(Window* w)
{
	for (UiElement* element : m_Element)
		element->Draw(w);
}

HealthBar::HealthBar(int* lifeVariable, Vector2f positionTopLeft, float elementSize)
{
	m_LifeVariable = lifeVariable; m_PositionTopLeft = positionTopLeft; m_ElementSize = elementSize;
	maxLifeAmount = *m_LifeVariable;

	for (int i = 1; i <= *m_LifeVariable; i++)
	{
		Entity* newElement = new Entity();

		Vector2f pos;
		pos.y = m_PositionTopLeft.y;
		pos.x = positionTopLeft.x + (elementSize + 10.f) * i ;

		newElement->SetSize({ elementSize,elementSize });
		newElement->SetPosition(pos);
		newElement->SetCollider(false, ColliderType::Non);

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
	for (Entity* element : m_HealthBarElement)
		element->Draw(w);
}

