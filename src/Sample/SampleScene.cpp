#include "SampleScene.h"
#include "Application/ApplicationInfo.h"
#include "Lib2d/Debug.h"
#include "Distortion_engine/InputManager.h"

void SampleScene::OnInitialize()
{
	Entity1 = CreateEntity<SampleEntity>({ 50, 50 }, 25, ApplicationInfo::GetTemplateLink());
	Entity2 = CreateEntity<SampleEntity>({ 200, 300 }, 25, ApplicationInfo::GetTemplateLink());

	Entity1->SetRigBody(true);
	Entity2->SetRigBody(true);

	CreatWall({ 300,100 }, { 10,10 }, "");

	SetIsSceneLimited(true);
}

void SampleScene::OnUpdate()
{
	if (Entity1->IsInside(InputManager::Get()->GetMousePosition()))
		Entity1->GoToPosition(Entity2->GetPosition(), 100);

	if (InputManager::Get()->IsKeyRelease(Key_echap))
		m_SceneCompleted = true;

	if (InputManager::Get()->IsKeyDown(Key_d))
	{
		ApplicationInfo::IsDebugDraw = !ApplicationInfo::IsDebugDraw;
	}
}

