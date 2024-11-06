#pragma once

#ifndef SCRIPTMANAGER_H
#define SCRIPTMANAGER_H

#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>
#include "GraphicsManager.h"
#include "InputManager.h"
#include "ResourceManager.h"
#include "ECS.h"

class ScriptManager {
public:
	void Startup(GraphicsManager& graphics, InputManager& input, ResourceManager& resource, ScriptManager& script, ECS& ecs);
	bool LoadScript(const char* name, const char* path);
	sol::protected_function getScript(const char* name);
	void runScript(const char* name);
	void updateScripts(ECS& ecs);
};

#endif