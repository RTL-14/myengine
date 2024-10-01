#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include <chrono>
#include <iostream>
#include <thread>
#include "Engine.h"
#include "GraphicsManager.h"
#include "InputManager.h"
#include "ResourceManager.h"
#include "spdlog/spdlog.h"
#include <functional>

GraphicsManager graphics;
InputManager input;
ResourceManager resource;

void Engine::Startup() {
	graphics.Startup();
	input.Startup(graphics.getWindow());
}

void Engine::Shutdown() {
	graphics.Shutdown();
}

void Engine::RunGameLoop(std::function<void()> UpdateCallback) {
	using namespace std::chrono_literals;
	
	const char* name = "face";
	const char* path = resource.ResolvePath(R"(C:\Users\ldefa\Desktop\Coding\myengine\assets\sprites\face.png)");

	while (1) {
		auto t1 = std::chrono::steady_clock::now();

		input.Update();
		if (graphics.quit()) { break; }

		if (input.spacePressed()) {
			UpdateCallback();
		}

		graphics.LoadTexture(name, path);
		graphics.drawName(name);

		auto t2 = std::chrono::steady_clock::now();

		while (std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count() < 17) {
			t2 = std::chrono::high_resolution_clock::now();
		}
	}
}