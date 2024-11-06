#include "ScriptManager.h"
#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>
#include "GraphicsManager.h"
#include "InputManager.h"
#include "ResourceManager.h"
#include <vector>
#include "Types.h"
#include "ECS.h"

using namespace std;
using namespace myEngine;

sol::state lua;
std::unordered_map< const char*, sol::protected_function > sMap = {};

void ScriptManager::Startup(GraphicsManager& graphics, InputManager& input, ResourceManager& resource, ScriptManager& script, ECS& ecs) {
	
	lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::table);
	lua.script("math.randomseed(0)");

	lua.new_enum("KEYBOARD",
		"space", input_code::space,
		"a", input_code::a,
		"s", input_code::s,
		"d", input_code::d,
		"z", input_code::z,
		"x", input_code::x,
		"c", input_code::c,
		"right", input_code::right,
		"left", input_code::left,
		"up", input_code::up,
		"down", input_code::down,
		"escape", input_code::escape,
		"enter", input_code::enter
	);

	lua.set_function("keyPressed", [&](const int keycode) { return input.keyPressed(keycode); });

	lua.set_function("loadImage", [&](const char* name, const char* path) {return graphics.LoadTexture(name, path); });
	lua.set_function("loadScript", [&](const char* name, const char* path) {return script.LoadScript(name, path); });

	lua.set_function("Quit", [&]() {return graphics.quit(); });

	lua.set_function("Draw", [&](const vector< Sprite >& sprites) {return graphics.Draw(sprites); });

	lua.set_function("Resolve", [&](const char* path) {return resource.ResolvePath(path); });

	lua.set_function("getX", [&](int eID) {return ecs.getX(eID); });
	lua.set_function("getY", [&](int eID) {return ecs.getY(eID); });
	lua.set_function("changePos", [&](int eID, int xmod, int ymod) {return ecs.changePos(eID, xmod, ymod); });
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

sol::protected_function ScriptManager::getScript(const char* name) {
	return sMap[name];
}

void ScriptManager::runScript(const char* name) {
	sMap[name]();
}

void ScriptManager::updateScripts(ECS& ecs) {
	component_code codes[1] = { component_code::script };
	vector<Script> Scripts = {};

	ecs.forEach(codes, [&](Entity e) {
		Scripts.push_back(e.script);
		});

	for (int i = 0; i < Scripts.size(); i++) {
		runScript(Scripts[i].name);
	}
}