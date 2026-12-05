#pragma once

#include <vulkan/vulkan.h>
#include <vector>

namespace EngineSync {
	constexpr uint32_t gMAX_FRAMES_IN_FLIGHT = 2;

	extern std::vector<VkFence> gPreviousCmdsDoneFences;
	extern std::vector<VkSemaphore> gImageReturnedSemaphore;
	extern std::vector<VkSemaphore> gCmdsDoneSemaphores;

	void Init();
	void Clean();
}