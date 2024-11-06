#pragma once

#ifndef ENGINE_H
#define ENGINE_H

#include <functional>
#include "Types.h"
using namespace myEngine;

class Engine {
	public:
		void Startup();
		void Shutdown();
		void RunGameLoop(std::function<void()> UpdateCallback);
		void Draw();
		void LoadTexture(const char* name, const char* path);
		void LoadScript(const char* name, const char* path);
		bool KeyPressed(int key);
		int createE();
		void setE(int eID, Entity e);
		Entity getE(int eID);
		const char* ResolvePath(const char* pathName);
};

#endif