#include "EngineSync.h"
#include "Vulkan/Managers/VulkanDeviceManager.h"
#include "Utility/VulkanUtil.h"
#include "EngineFramesInFlight.h"

namespace EngineSync {
	std::vector<VkFence> gPreviousCmdsDoneFences(EngineFramesInFlight::gMAX_FRAMES_IN_FLIGHT);
	std::vector<VkSemaphore> gImageIdleSemaphores(EngineFramesInFlight::gMAX_FRAMES_IN_FLIGHT);
	std::vector<VkSemaphore> gCmdsDoneSemaphores(EngineFramesInFlight::gMAX_FRAMES_IN_FLIGHT);

	static void InitFences() {
		VkFenceCreateInfo fenceCreate{
			.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
			.flags = VK_FENCE_CREATE_SIGNALED_BIT
		};
	
		for(VkFence& fence : gPreviousCmdsDoneFences) {
			VK_CHECK(vkCreateFence(gDevice, &fenceCreate, nullptr, &fence))
		}
	}

	static void InitSemaphores() {
		VkSemaphoreCreateInfo semaphoreCreate{
			.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
		};

		for(VkSemaphore& semaphore : gImageIdleSemaphores) {
			VK_CHECK(vkCreateSemaphore(gDevice, &semaphoreCreate, nullptr, &semaphore))
		}
		for(VkSemaphore& semaphore : gCmdsDoneSemaphores) {
			VK_CHECK(vkCreateSemaphore(gDevice, &semaphoreCreate, nullptr, &semaphore))
		}
	}

	void Init() {
		InitFences();
		InitSemaphores();
	}

	void Clean() {
		for(VkFence fence : gPreviousCmdsDoneFences) {
			vkDestroyFence(gDevice, fence, nullptr);
		}
		for(VkSemaphore semaphore : gImageIdleSemaphores) {
			vkDestroySemaphore(gDevice, semaphore, nullptr);
		}
		for(VkSemaphore semaphore : gCmdsDoneSemaphores) {
			vkDestroySemaphore(gDevice, semaphore, nullptr);
		}
	}
}