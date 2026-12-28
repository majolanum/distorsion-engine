#include "SpaceShip.h"
#include "ShootingScene.h"
#include "Bullet.h"
#include "Application/ApplicationInfo.h"
#include "ShootingGame.h"

void SpaceShip::Hited(Bullet* bullet)
{
}

void SpaceShip::Shoot(int bulletType)
{
	ApplicationInfo::ActualGame->GetActualScene()->NewEntity<Bullet>({ 200,200 }, { 20,20 }, ApplicationInfo::GetTemplateLink());
}
