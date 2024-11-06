#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include <chrono>
#include <iostream>
#include <thread>
#include "Engine.h"
#include "GraphicsManager.h"
#include "InputManager.h"
#include "ResourceManager.h"
#include <functional>
#include "ScriptManager.h"
#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>
#include "Types.h"
#include "ECS.h"
#include <algorithm>
#include <vector>

using namespace std;
using namespace myEngine;

GraphicsManager graphics;
InputManager input;
ResourceManager resource;
ScriptManager scripts;
ECS ecs;

void Engine::Startup() {
	graphics.Startup();
	input.Startup(graphics.getWindow());
	scripts.Startup(graphics, input, resource, scripts, ecs);
}

void Engine::Shutdown() {
	graphics.Shutdown();
}

void Engine::RunGameLoop(std::function<void()> UpdateCallback) {
	using namespace std::chrono_literals;

	while (1) {
		auto t1 = std::chrono::steady_clock::now();

		input.Update();
		if (graphics.quit()) { break; }

		scripts.updateScripts(ecs);

		UpdateCallback();

		auto t2 = std::chrono::steady_clock::now();

		while (std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count() < 17) {
			t2 = std::chrono::high_resolution_clock::now();
		}
	}
}

void Engine::Draw() {

	component_code codes[1] = { component_code::sprite };
	vector<Sprite> sprites = {};
	
	ecs.forEach(codes, [&](Entity e) {
		sprites.push_back(e.sprite);
		});
	
	graphics.Draw(sprites);
}

void Engine::LoadTexture(const char* name, const char* path) {
	graphics.LoadTexture(name, path);
}

void Engine::LoadScript(const char* name, const char* path) {
	scripts.LoadScript(name, path);
}

bool Engine::KeyPressed(int key) {
	return input.keyPressed(key);
}

int Engine::createE() {
	return ecs.createEntity();
}

void Engine::setE(int eID, Entity e) {
	ecs.setEntity(eID, e);
}

Entity Engine::getE(int eID) {
	return ecs.getEntity(eID);
}

const char* Engine::ResolvePath(const char* pathName) {
	return resource.ResolvePath(pathName);
}