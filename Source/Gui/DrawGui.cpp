#include "DrawGui.h"
#include "ImGUI/imgui.h"
#include "ImGUI/imgui_internal.h"
#include "ImGUI/imgui_impl_glfw.h"
#include "ImGUI/imgui_impl_vulkan.h"
#include "Vulkan/Managers/VulkanPhysicalDeviceManager.h"
#include "Vulkan/Managers/VulkanSwapchainManager.h"
#include "Utility/VulkanUtil.h"
#include "DrawGuiTools.h"
#include <iostream>
#include <vector>

namespace DrawGui {
	auto marketCap = [](std::vector<char>* pBuffer) -> void {
		DrawGuiTools::SeparatorText(14.0f, "Market Capitalization");
		DrawGuiTools::InputText(13.0f, "Minimum (billions) ", pBuffer->data(), pBuffer->size());
	};
	DrawGuiTools::TextBox mcTextBox(marketCap, 128);

	auto stockSymbolList = [](std::vector<char>* pBuffer) -> void {
		DrawGuiTools::InputTextFill(pBuffer->data(), pBuffer->size());
	};
	DrawGuiTools::TextBox ssTextBox(stockSymbolList, 128);

	static ImDrawData* WriteImGuiData() {
		ImGui_ImplVulkan_NewFrame();
		ImGui_ImplGlfw_NewFrame();

		ImGui::NewFrame();

		ImGui::Begin("Percolator");

		mcTextBox.draw();

		const char* text = mcTextBox.pTextBuffer->data();
		std::cout << text << '\n';

		ImGui::End();

		ImGui::Begin("Stock Symbols");

		ssTextBox.draw();

		const char* text2 = ssTextBox.pTextBuffer->data();
		std::cout << text2 << '\n';

		ImGui::End();

		ImGui::Render();

		return ImGui::GetDrawData();
	}

	struct InsertImageMemoryBarrier {
		VkPipelineStageFlags2 srcStageMask{};
		VkAccessFlags2 srcAccessMask{};
		VkPipelineStageFlags2 dstStageMask{};
		VkAccessFlags2 dstAccessMask{};
		VkImageLayout oldLayout{};
		VkImageLayout newLayout{};
		VkImage image{};
	};

	static void insertImageMemoryBarrier(VkCommandBuffer commandBuffer, InsertImageMemoryBarrier dependencies) {
		const uint32_t DEFAULT_SRC_QUEUE_FAMILY_INDEX = VulkanPhysicalDeviceManager::gGraphicsQueueFamilyIndex;
		const uint32_t DEFAULT_DST_QUEUE_FAMILY_INDEX = VulkanPhysicalDeviceManager::gGraphicsQueueFamilyIndex;
		const VkImageSubresourceRange DEFAULT_IMAGE_SUBRESOURCE_RANGE{
			VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1
		};

		VkImageMemoryBarrier2 imageMemoryBarrier{
			.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
			.srcStageMask = dependencies.srcStageMask,
			.srcAccessMask = dependencies.srcAccessMask,
			.dstStageMask = dependencies.dstStageMask,
			.dstAccessMask = dependencies.dstAccessMask,
			.oldLayout = dependencies.oldLayout,
			.newLayout = dependencies.newLayout,
			.srcQueueFamilyIndex = DEFAULT_SRC_QUEUE_FAMILY_INDEX,
			.dstQueueFamilyIndex = DEFAULT_DST_QUEUE_FAMILY_INDEX,
			.image = dependencies.image,
			.subresourceRange = DEFAULT_IMAGE_SUBRESOURCE_RANGE
		};
		VkDependencyInfo dependencyInfo{
			.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
			.imageMemoryBarrierCount = 1,
			.pImageMemoryBarriers = &imageMemoryBarrier
		};
		vkCmdPipelineBarrier2(commandBuffer, &dependencyInfo);
	}

	void RecordDraw(VkCommandBuffer commandBuffer, uint32_t imageIndex) {
		vkResetCommandBuffer(commandBuffer, VK_NO_FLAGS);

		VkCommandBufferBeginInfo beginInfo{
			.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
			.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT
		};
		vkBeginCommandBuffer(commandBuffer, &beginInfo);

		insertImageMemoryBarrier(commandBuffer, {
			.srcStageMask = VK_PIPELINE_STAGE_2_NONE,
			.srcAccessMask = VK_ACCESS_2_NONE,
			.dstStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
			.dstAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
			.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
			.newLayout = VK_IMAGE_LAYOUT_GENERAL,
			.image = VulkanSwapchainManager::gImages[imageIndex]
		});

		VkRenderingAttachmentInfo imageAttachment{
			.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
			.imageView = VulkanSwapchainManager::gImageViews[imageIndex],
			.imageLayout = VK_IMAGE_LAYOUT_GENERAL,
			.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
			.storeOp = VK_ATTACHMENT_STORE_OP_STORE,
			.clearValue = VkClearValue{VkClearColorValue{0.392f, 0.655f, 1.0f, 1.0f}}
		};
		VkRenderingInfo renderingInfo{
			.sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
			.renderArea = VkRect2D{VkOffset2D{0, 0}, VulkanSwapchainManager::gImageExtent},
			.layerCount = 1,
			.colorAttachmentCount = 1,
			.pColorAttachments = &imageAttachment
		};
		vkCmdBeginRendering(commandBuffer, &renderingInfo);

		ImDrawData* pDrawData = WriteImGuiData();
		ImGui_ImplVulkan_RenderDrawData(pDrawData, commandBuffer);

		vkCmdEndRendering(commandBuffer);

		insertImageMemoryBarrier(commandBuffer, {
			.srcStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
			.srcAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
			.dstStageMask = VK_PIPELINE_STAGE_2_NONE,
			.dstAccessMask = VK_ACCESS_2_NONE,
			.oldLayout = VK_IMAGE_LAYOUT_GENERAL,
			.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
			.image = VulkanSwapchainManager::gImages[imageIndex]
		});

		vkEndCommandBuffer(commandBuffer);
	}
}