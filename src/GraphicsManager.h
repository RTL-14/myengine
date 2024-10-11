#pragma once

#ifndef GRAPHICSMANAGER_H
#define GRAPHICSMANAGER_H

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include <vector>

struct Sprite;

class GraphicsManager {
	public:
		GLFWwindow* getWindow();
		void Startup();
		void Shutdown();
		void Draw(const std::vector< Sprite >& sprites);
		void drawName(const char* name);
		bool quit();
		bool LoadTexture(const char* name, const char* path);
};

#endif