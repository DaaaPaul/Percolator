#pragma once

#include <cstdint>

namespace EngineFramesInFlight {
	extern uint32_t gFrameInFlightIndex;
	constexpr uint32_t gMAX_FRAMES_IN_FLIGHT = 2;
	
	void IncrementFrameInFlightIndex();
}