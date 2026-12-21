#include "Engine.h"
#include "Utility/VulkanUtil.h"
#include "Vulkan/Managers/VulkanDeviceManager.h"
#include "Vulkan/Managers/VulkanSwapchainManager.h"
#include "Glfw/Managers/GlfwWindowManager.h"
#include "EngineSync.h"
#include "EngineCommandBuffers.h"
#include "EngineFramesInFlight.h"
#include "Gui/DrawGui.h"
#include <iostream>

#define RENDER_USINGS \
	using namespace EngineSync; \
	using namespace EngineCommandBuffers; \
	using namespace EngineFramesInFlight; \
	using VulkanSwapchainManager::gSwapchain;

namespace Engine {
	static void Render() {
		RENDER_USINGS

		VK_CHECK(vkWaitForFences(gDevice, 1, &gPreviousCmdsDoneFences[gFrameInFlightIndex], VK_TRUE, UINT64_MAX))
		vkResetFences(gDevice, 1, &gPreviousCmdsDoneFences[gFrameInFlightIndex]);
		

		uint32_t nextImageIndex = UINT32_MAX;
		VkResult acquireResult = vkAcquireNextImageKHR(gDevice, gSwapchain, UINT64_MAX, gImageIdleSemaphores[gFrameInFlightIndex], VK_NULL_HANDLE, &nextImageIndex);
		
		DrawGui::RecordDraw(gCommandBuffers[gFrameInFlightIndex], nextImageIndex);

		VkSemaphoreSubmitInfo waitSemaphoreInfo{
			.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
			.semaphore = gImageIdleSemaphores[gFrameInFlightIndex],
			.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT
		};
		VkCommandBufferSubmitInfo cmdsInfo{
			.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
			.commandBuffer = gCommandBuffers[gFrameInFlightIndex]
		};
		VkSemaphoreSubmitInfo signalSemaphoreInfo{
			.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
			.semaphore = gCmdsDoneSemaphores[gFrameInFlightIndex],
			.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT
		};
		VkSubmitInfo2 submitInfo{
			.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
			.waitSemaphoreInfoCount = 1,
			.pWaitSemaphoreInfos = &waitSemaphoreInfo,
			.commandBufferInfoCount = 1,
			.pCommandBufferInfos = &cmdsInfo,
			.signalSemaphoreInfoCount = 1,
			.pSignalSemaphoreInfos = &signalSemaphoreInfo
		};

		VkResult queueSubmitResult = vkQueueSubmit2(VulkanDeviceManager::gGraphicsQueue, 1, &submitInfo, gPreviousCmdsDoneFences[gFrameInFlightIndex]);
		
		VkPresentInfoKHR presentInfo{
			.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
			.waitSemaphoreCount = 1,
			.pWaitSemaphores = &gCmdsDoneSemaphores[gFrameInFlightIndex],
			.swapchainCount = 1,
			.pSwapchains = &VulkanSwapchainManager::gSwapchain,
			.pImageIndices = &nextImageIndex
		};
		VkResult queuePresentResult = vkQueuePresentKHR(VulkanDeviceManager::gGraphicsQueue, &presentInfo);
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

			Render();
			EngineFramesInFlight::IncrementFrameInFlightIndex();
		}

		VK_CHECK(vkDeviceWaitIdle(gDevice));
	}
}