#include "SampleEntity.h"
#include"SampleScene.h"
#include "Application/ApplicationInfo.h"
#include "Distortion_engine/UiManager.h"

void SampleEntity::OnInitialize()
{
	SetRigBody(true);
	UiManager::Get()->SetHealthBar(&test, { 0,0 }, 20.f, ApplicationInfo::GetTemplateLink(), ApplicationInfo::GetTemplateLink());
}

void SampleEntity::OnUpdate()
{
	
}

void SampleEntity::OnCollide(Entity* collideWith)
{
	if (dynamic_cast<SampleEntity*>(collideWith))
	{
		isCollide = true;
	}
	
}
