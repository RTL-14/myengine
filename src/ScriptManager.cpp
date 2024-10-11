#include "ScriptManager.h"
#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>
#include "GraphicsManager.h"
#include "InputManager.h"
#include "ResourceManager.h"

sol::state lua;
std::unordered_map< const char*, sol::protected_function > sMap = {};

void ScriptManager::Startup(GraphicsManager graphics, InputManager input, ResourceManager resource, ScriptManager script) {
	lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::table);
	lua.script("math.randomseed(0)");
	lua.set_function("keyPressed", [&](const int keycode) { return input.keyPressed(keycode); });
	lua.set_function("loadImage", [&](const char* name, const char* path) {return graphics.LoadTexture(name, path); });
	lua.set_function("loadScript", [&](const char* name, const char* path) {return script.LoadScript(name, path); });
	lua.set_function("Quit", [&]() {return graphics.quit(); });
	lua.set_function("Draw", [&](const char* name) {return graphics.drawName(name); });
	lua.set_function("Resolve", [&](const char* path) {return resource.ResolvePath(path); });
}

bool ScriptManager::LoadScript(const char* name, const char* path) {
	sol::load_result file = lua.load_file(path);

	if (!file.valid()) {
		return false; 
	}

	sol::protected_function script = file;

	if (sMap.contains(name)) {
		sMap.erase(name);
	}
	sMap[name] = script;
	return true;
}

bool ScriptManager::runScript(const char* name) {
	return sMap[name]();
}

sol::protected_function ScriptManager::getScript(const char* name) {
	return sMap[name];
}