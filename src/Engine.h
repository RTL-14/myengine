#pragma once

#ifndef ENGINE_H
#define ENGINE_H

#include <functional>

class Engine {
	public:
		void Startup();
		void Shutdown();
		void RunGameLoop(std::function<void()> UpdateCallback);
};

#endif