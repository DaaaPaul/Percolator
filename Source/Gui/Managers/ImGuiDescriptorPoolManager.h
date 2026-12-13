#pragma once

#include <vulkan/vulkan.h>

namespace ImGuiDescriptorPoolManager {
	extern VkDescriptorPool gDescriptorPool;

	void Init();
	void Clean();
}