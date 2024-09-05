#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include <chrono>
#include <iostream>
#include <thread>
#include "Engine.h"
#include "GraphicsManager.h"
#include "spdlog/spdlog.h"

GraphicsManager graphics;

void Engine::Startup() {
	graphics.Startup();
}

void Engine::Shutdown() {
	graphics.Shutdown();
}

void Engine::RunGameLoop() {
	using namespace std::chrono_literals;
	int i = 0;
	//this is here just for now so the loop stops after 10 seconds if the fps is working properly
	//has been working properly when testing
	while (i < 600) {
		auto t1 = std::chrono::steady_clock::now();

		graphics.Draw();
		i++;

		auto t2 = std::chrono::steady_clock::now();

		while (std::chrono::duration_cast<std::chrono::milliseconds>(t2 - t1).count() < 17) {
			t2 = std::chrono::high_resolution_clock::now();
		}
	}
}