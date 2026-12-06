#pragma once

#include <cstdint>
#include "Vulkan/Managers/VulkanSwapchainManager.h"

namespace EngineFramesInFlight {
	extern uint32_t gFrameInFlightIndex;
	constexpr uint32_t gMAX_FRAMES_IN_FLIGHT = VulkanSwapchainManager::gIMAGE_COUNT;
	
	void IncrementFrameInFlightIndex();
}