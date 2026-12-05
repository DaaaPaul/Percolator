#pragma once

#include <vulkan/vulkan.h>
#include <cassert>

#define VK_CHECK(result) \
	if(result != VK_SUCCESS) { \
		assert(false && #result); \
	}

#define VK_NO_FLAGS 0U