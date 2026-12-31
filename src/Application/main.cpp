#include "main.h"
#include "Application/Application.h"
#include "Application/ApplicationInfo.h"
#include "Sample/SampleGame.h"
#include "Shootem_up/ShootingGame.h"

int main(int argc, char* argv[])
{
	srand(time(NULL));
	Application* App = Application::Get();
	App->AddGame<SampleGame>("test",ApplicationInfo::GetTemplateLink());
	App->AddGame<ShootingGame>("Shoot'em up", "../../res/Shootem_up/HearthFull.png");
	App->LauchApp("Distortion engine",1280,720);

	return 0;
}