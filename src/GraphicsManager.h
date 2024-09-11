#pragma once

#ifndef GRAPHICSMANAGER_H
#define GRAPHICSMANAGER_H

class GraphicsManager {
	public:
		GLFWwindow* getWindow();
		void Startup();
		void Shutdown();
		void Draw();
		bool quit();
};

#endif