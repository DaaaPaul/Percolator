#pragma once

#include <vulkan/vulkan.h>
#include "Glfw/Managers/GlfwWindowManager.h"

namespace VulkanSurfaceManager {
	extern VkSurfaceKHR gSurface;

	void Init();
	void Clean();
}