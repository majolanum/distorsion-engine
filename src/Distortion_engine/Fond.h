#pragma once
#include "Lib2d/Sprite.h"

#include <vector>

class SingleImage : public Sprite
{
	float m_VelocityX;

	void SetVelocity(float velocityX) { m_VelocityX = velocityX; }
	void Update();

	friend class Layer;
};

class Layer
{
	std::vector<SingleImage*> m_Images;
	void Initialize(std::string texturePath, float velocity);
	void Update();
	void DrawLayer(Window*w);

	~Layer();

	friend class Fond;
};

class Fond
{
private:
	std::vector<Layer*> m_AllLayer;
	Fond() {}
	static Fond* instance;

public:
	static Fond* Get();
	void Update();
	void DrawFond(Window*w);
	void AddLayer(std::string texturePath, float velocity);
	void ClearLayer();
};

