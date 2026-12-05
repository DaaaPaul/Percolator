#pragma once

#include <vulkan/vulkan.h>
#include <vector>

namespace EngineSync {
	extern std::vector<VkFence> gPreviousCmdsDoneFences;
	extern std::vector<VkSemaphore> gImageIdleSemaphores;
	extern std::vector<VkSemaphore> gCmdsDoneSemaphores;

	void Init();
	void Clean();
}