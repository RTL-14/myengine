#pragma once

#ifndef INPUTMANAGER_H
#define INPUTMANAGER_H

class InputManager {
public:
	void Startup(GLFWwindow* w);
	void Shutdown();
	void Update();
	bool keyPressed(int key);
};

#endif