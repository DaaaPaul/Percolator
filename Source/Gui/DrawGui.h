#pragma once

#include <vulkan/vulkan.h>

namespace DrawGui {
	void RecordDraw(VkCommandBuffer commandBuffer, uint32_t imageIndex);
}