#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include <chrono>
#include <iostream>
#include <thread>
#include "Engine.h"
#include "GraphicsManager.h"
#include "InputManager.h"
#include "spdlog/spdlog.h"
#include <functional>

GraphicsManager graphics;
InputManager input;

void Engine::Startup() {
	graphics.Startup();
	input.Startup(graphics.getWindow());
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

		if (input.spacePressed()) {
			UpdateCallback();
		}

		graphics.Draw();

		auto t2 = std::chrono::steady_clock::now();

		while (std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count() < 17) {
			t2 = std::chrono::high_resolution_clock::now();
		}
	}
}