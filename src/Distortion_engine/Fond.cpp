#include "Fond.h"
#include "Application/ApplicationInfo.h"

void SingleImage::Update()
{
	m_Position.x += m_VelocityX * ApplicationInfo::GetDeltaTime();
	float posX = m_Position.x + m_Width;

	if (posX < 0.f)
		m_Position.x = ApplicationInfo::GetWindowWidth();
}

void Layer::Initialize(std::string texturePath, float velocityX)
{
	for (int i = 0; i < 3; i++)
	{
		SingleImage* newImage = new SingleImage();
		newImage->ChangeTexturePath(texturePath);

		newImage->m_Width = ApplicationInfo::GetWindowWidth() * 0.5f;
		newImage->m_Height = ApplicationInfo::GetWindowHeight();

		newImage->m_Position.x = (newImage->m_Width * i);
		newImage->m_Position.y = 0;

		newImage->SetVelocity(velocityX);

		m_Images.push_back(newImage);
	}
}

void Layer::Update()
{
	for (SingleImage* SI : m_Images)
		SI->Update();
}

void Layer::DrawLayer(Window* w)
{
	for (SingleImage* SI : m_Images)
		SI->Draw(w);
}

Layer::~Layer()
{
	m_Images.clear();
}

Fond* Fond::instance = nullptr;

Fond* Fond::Get()
{
	if (instance == nullptr)
		instance = new Fond();
	return instance;
}

void Fond::Update()
{
	for (Layer* layer : m_AllLayer)
		layer->Update();
}

void Fond::DrawFond(Window* w)
{
	for (Layer* layer : m_AllLayer)
		layer->DrawLayer(w);
}

void Fond::AddLayer(std::string texturePath, float velocityX)
{
	Layer* newLayer = new Layer();
	newLayer->Initialize(texturePath, -velocityX);
	m_AllLayer.push_back(newLayer);
}

void Fond::ClearLayer()
{
	m_AllLayer.clear();
}
