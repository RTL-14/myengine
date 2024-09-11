#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include "GraphicsManager.h"
#include <iostream>
#include "spdlog/spdlog.h"

GLFWwindow* window;

GLFWwindow* GraphicsManager::getWindow() {
	return window;
}

void GraphicsManager::Startup() {
	glfwInit();
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	window = glfwCreateWindow(1000, 1000, "game_window", false ? glfwGetPrimaryMonitor() : 0, 0);
	if (!window)
	{
		std::cerr << "Failed to create a window." << std::endl;
		glfwTerminate();
	}
	glfwSetWindowAspectRatio(window, 1000, 1000);
}

void GraphicsManager::Shutdown() {
	glfwTerminate();
}

void GraphicsManager::Draw() {
	return;
}

bool GraphicsManager::quit() {
	if (glfwWindowShouldClose(window)) { return true; }
	return false;
}