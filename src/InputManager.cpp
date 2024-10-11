#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include "InputManager.h"
#include "GraphicsManager.h"

GLFWwindow* Gwindow;

void InputManager::Startup(GLFWwindow* w){
	glfwInit();
	Gwindow = w;
}

void InputManager::Shutdown() {
	glfwTerminate();
}

void InputManager::Update(){
	glfwPollEvents();
}

bool InputManager::keyPressed(int key) {
	if (glfwGetKey(Gwindow, key) == GLFW_PRESS) {
		return true;
	}
	return false;
}