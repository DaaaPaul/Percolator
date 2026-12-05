#include "EngineFramesInFlight.h"

namespace EngineFramesInFlight {
	uint32_t gFrameInFlightIndex = 0;

	void IncrementFrameInFlightIndex() {
		gFrameInFlightIndex = (gFrameInFlightIndex + 1) % gMAX_FRAMES_IN_FLIGHT;
	}
}