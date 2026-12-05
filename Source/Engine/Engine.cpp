#include "Engine.h"
#include "Utility/VulkanUtil.h"
#include "Vulkan/Managers/VulkanDeviceManager.h"
#include "Vulkan/Managers/VulkanSwapchainManager.h"
#include "Glfw/Managers/GlfwWindowManager.h"

namespace Engine {
	VkFence gFence = VK_NULL_HANDLE;

	static void InitFence() {
		VkFenceCreateInfo fenceCreate{
			.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
			.flags = VK_FENCE_CREATE_SIGNALED_BIT
		};

		VK_CHECK(vkCreateFence(gDevice, &fenceCreate, nullptr, &gFence));
	}

	void Init() {
		InitFence();
	}

	static void Render() {
		uint32_t acquiredImageIndex = UINT32_MAX;
		VK_CHECK(vkAcquireNextImageKHR(gDevice, VulkanSwapchainManager::gSwapchain, UINT64_MAX, VK_NULL_HANDLE, gFence, &acquiredImageIndex));


	}

	static void RunLoopGlfwProcessKeys() {
		if(glfwGetKey(GlfwWindowManager::gGlfwWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
			glfwSetWindowShouldClose(GlfwWindowManager::gGlfwWindow, GLFW_TRUE);
		}
	}

	void Run() {
		while(!glfwWindowShouldClose(GlfwWindowManager::gGlfwWindow)) {
			glfwPollEvents();
			RunLoopGlfwProcessKeys();

			//Render();
		}

		VK_CHECK(vkDeviceWaitIdle(gDevice));
	}

	void Clean() {
		vkDestroyFence(gDevice, gFence, nullptr);
	}
}