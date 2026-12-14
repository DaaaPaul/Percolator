#include <cassert>
#include "GlfwWindowManager.h"

namespace GlfwWindowManager {
	GLFWwindow* gGlfwWindow = nullptr;

	static void InitGlfwState() {
		glfwInit();
		glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	}

	static void SetGlfwCallbacks() {
	
	}

	void Init() {
		InitGlfwState();

		gGlfwWindow = glfwCreateWindow(gWINDOW_WIDTH, gWINDOW_HEIGHT, "Percolator", nullptr, nullptr);
		if(!gGlfwWindow) {
			assert(false && "glfwCreateWindow returned nullptr");
		}

		SetGlfwCallbacks();
	}

	void Clean() {
		glfwDestroyWindow(gGlfwWindow);
		glfwTerminate();
	}
}