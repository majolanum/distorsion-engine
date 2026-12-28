#include "Player.h"
#include"Distortion_engine/InputManager.h"


void Player::OnInitialize()
{

}

void Player::OnUpdate()
{
	Move();
}

void Player::Move()
{
	Vector2f pos = GetPosition();

	if (InputManager::Get()->IsKeyDown(Key_z))
		GoToDirection({ pos.x ,pos.y - 10 },m_PlayerSpeed);
	if (InputManager::Get()->IsKeyDown(Key_q))
		GoToDirection({ pos.x - 10,pos.y }, m_PlayerSpeed);
	if (InputManager::Get()->IsKeyDown(Key_s))
		GoToDirection({ pos.x ,pos.y + 10 }, m_PlayerSpeed);
	if (InputManager::Get()->IsKeyDown(Key_d))
		GoToDirection({ pos.x + 10,pos.y }, m_PlayerSpeed);
	std::cout << pos.x << '/' << pos.y << std::endl;
}
