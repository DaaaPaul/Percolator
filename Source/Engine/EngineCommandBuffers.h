#pragma once

#include <vulkan/vulkan.h>
#include <vector>

namespace EngineCommandBuffers {
	extern VkCommandPool gCommandPool;
	extern std::vector<VkCommandBuffer> gCommandBuffers;

	void Init();
	void Clean();
}