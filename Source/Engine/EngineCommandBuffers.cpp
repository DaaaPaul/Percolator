#include "EngineCommandBuffers.h"
#include "Vulkan/Managers/VulkanPhysicalDeviceManager.h"
#include "Vulkan/Managers/VulkanDeviceManager.h"
#include "Utility/VulkanUtil.h"
#include "EngineFramesInFlight.h"

namespace EngineCommandBuffers {
	VkCommandPool gCommandPool = VK_NULL_HANDLE;
	std::vector<VkCommandBuffer> gCommandBuffers(EngineFramesInFlight::gMAX_FRAMES_IN_FLIGHT);

	static void InitCommandPool() {
		VkCommandPoolCreateInfo commandPoolCreate{
			.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
			.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT | VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
			.queueFamilyIndex = VulkanPhysicalDeviceManager::gGraphicsQueueFamilyIndex
		};

		VK_CHECK(vkCreateCommandPool(gDevice, &commandPoolCreate, nullptr, &gCommandPool))
	}

	static void InitCommandBuffers() {
		VkCommandBufferAllocateInfo commandBufferCreate{
			.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
			.commandPool = gCommandPool,
			.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
			.commandBufferCount = EngineFramesInFlight::gMAX_FRAMES_IN_FLIGHT
		};

		VK_CHECK(vkAllocateCommandBuffers(gDevice, &commandBufferCreate, gCommandBuffers.data()))
	}

	void Init() {
		InitCommandPool();
		InitCommandBuffers();
	}

	void Clean() {
		vkFreeCommandBuffers(gDevice, gCommandPool, EngineFramesInFlight::gMAX_FRAMES_IN_FLIGHT, gCommandBuffers.data());
		vkDestroyCommandPool(gDevice, gCommandPool, nullptr);
	}
}