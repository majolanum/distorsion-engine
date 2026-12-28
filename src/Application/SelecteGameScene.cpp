#include "SelecteGameScene.h"
#include "Application/ApplicationInfo.h"
#include "Distortion_engine/InputManager.h"

void SelecteGameScene::OnInitialize()
{
	m_SelectedGame.clear();
	m_AllGameIcon.clear();
	m_AllGameName.clear();
}

void SelecteGameScene::OnUpdate()
{
	for (GameIcon* GI : m_AllGameIcon)
	{
		if (GI->IsInside(InputManager::Get()->GetMousePosition()) && InputManager::Get()->IsKeyDown(Mouse_Left))
		{
			m_SceneCompleted = true;
			m_SelectedGame = GI->GetGameName();
		}
	}

	if (InputManager::Get()->IsKeyDown(Key_d))
	{
		ApplicationInfo::IsDebugDraw = !ApplicationInfo::IsDebugDraw;
	}
}

void SelecteGameScene::SetAllGame(std::map<std::string, std::string> gameList)
{
	float windowWidth = ApplicationInfo::GetWindowWidth();
	float windowHeight = ApplicationInfo::GetWindowHeight();
	float iconSize = 100.f;

	switch (gameList.size())
	{
	case 1:
	{
		Vector2f pos = { (windowWidth / 2) - iconSize / 2, (windowHeight / 2) - iconSize / 2 };

		auto it = gameList.begin();
		GameIcon* GI = CreateEntity<GameIcon>(pos, { iconSize ,iconSize }, it->first);
		GI->SetGameName(it->second);
		m_AllGameIcon.push_back(GI);
		break;
	}
	case 2:
	{
		float posX1 = (windowWidth / 3) - iconSize / 2;
		float posY1 = (windowHeight / 3) - iconSize / 2;
		int iterator = 1;

		for (auto it = gameList.begin(); it != gameList.end(); ++it)
		{
			Vector2f pos = { posX1 * iterator, posY1 };
			GameIcon* GI = CreateEntity<GameIcon>(pos, { iconSize, iconSize }, it->first);
			GI->SetGameName(it->second);
			m_AllGameIcon.push_back(GI);
			iterator++;
		}
		break;
	}
	}
}
