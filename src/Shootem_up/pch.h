#ifndef PCH_H
#define PCH_H

#include <iostream>
#include <vector>
#include <string>

#include "Lib2D/Vector2f.h"
#include "Distortion_engine/Utils.h"
#include "Distortion_engine/Game.h"
#include "Distortion_engine/Scene.h"
#include "Application/ApplicationInfo.h"

#define Info ApplicationInfo
#define CurrentGame ApplicationInfo::ActualGame

#define WindowWith ApplicationInfo::GetWindowWidth()
#define WindowHeight ApplicationInfo::GetWindowHeight()

#endif