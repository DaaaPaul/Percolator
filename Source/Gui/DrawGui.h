#pragma once

#include <vulkan/vulkan.h>
#include <vector>

namespace DrawGui {
	constexpr size_t TEXT_BOXES_COUNT = 2;

	void RecordDraw(VkCommandBuffer commandBuffer, uint32_t imageIndex);
}