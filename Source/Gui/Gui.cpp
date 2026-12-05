#include "Gui.h"
#include "Glfw/Managers/GlfwWindowManager.h"
#include "Vulkan/Managers/VulkanInstanceManager.h"
#include "Vulkan/Managers/VulkanDeviceManager.h"
#include "Vulkan/Managers/VulkanPhysicalDeviceManager.h"
#include "Vulkan/Managers/VulkanSwapchainManager.h"
#include "GuiDescriptorPool.h"
#include "Utility/VulkanUtil.h"

namespace Gui {
	ImGui_ImplVulkan_InitInfo gVulkanInitInfo{};

	static void ImGuiCheckFn(VkResult result) {
		VK_CHECK(result)
	}

	static void InitImGuiContext() {
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
	}

	static void InitImGuiIOContext() {
		ImGuiIO& io = ImGui::GetIO();
		io.DisplaySize.x = static_cast<float>(VulkanSwapchainManager::gImageExtent.width);
		io.DisplaySize.y = static_cast<float>(VulkanSwapchainManager::gImageExtent.height);
		io.ConfigFlags = ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableSetMousePos;
		io.BackendFlags = 0;

		ImGui_ImplGlfw_InitForVulkan(GlfwWindowManager::gGlfwWindow, true);
	}

	static void InitVulkanInitInfo() {
		gVulkanInitInfo.ApiVersion = VulkanInstanceManager::gVK_API_VERSION;
		gVulkanInitInfo.Instance = VulkanInstanceManager::gInstance;
		gVulkanInitInfo.PhysicalDevice = VulkanPhysicalDeviceManager::gPhysicalDevice;
		gVulkanInitInfo.Device = gDevice;
		gVulkanInitInfo.QueueFamily = VulkanPhysicalDeviceManager::gGraphicsQueueFamilyIndex;
		gVulkanInitInfo.Queue = VulkanDeviceManager::gGraphicsQueue;
		gVulkanInitInfo.DescriptorPool = GuiDescriptorPool::gDescriptorPool;
		gVulkanInitInfo.MinImageCount = VulkanSwapchainManager::gSurfaceCapabilities.minImageCount;
		gVulkanInitInfo.ImageCount = VulkanSwapchainManager::gIMAGE_COUNT;
		gVulkanInitInfo.PipelineInfoMain = ImGui_ImplVulkan_PipelineInfo{
			.MSAASamples = VK_SAMPLE_COUNT_1_BIT,
			.PipelineRenderingCreateInfo = VkPipelineRenderingCreateInfo{
				.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
				.colorAttachmentCount = 1,
				.pColorAttachmentFormats = &VulkanSwapchainManager::gIMAGE_FORMAT,
			}
		};
		gVulkanInitInfo.UseDynamicRendering = true;
		gVulkanInitInfo.CheckVkResultFn = &ImGuiCheckFn;

		ImGui_ImplVulkan_Init(&gVulkanInitInfo);
	}

	void Init() {
		InitImGuiContext();
		InitImGuiIOContext();
		InitVulkanInitInfo();
	}

	void Clean() {
		ImGui_ImplVulkan_Shutdown();
		ImGui_ImplGlfw_Shutdown();
		ImGui::DestroyContext();
	}

	static ImDrawData* WriteImGuiData() {
		ImGui_ImplVulkan_NewFrame();
		ImGui_ImplGlfw_NewFrame();

		ImGui::NewFrame();

		ImGui::ShowDemoWindow();

		ImGui::Render();

		ImDrawData* pDrawData = ImGui::GetDrawData();
		return pDrawData;
	}

	void RecordDraw(VkCommandBuffer commandBuffer, uint32_t imageIndex) {
		WriteImGuiData();

		vkResetCommandBuffer(commandBuffer, VK_NO_FLAGS);

		VkCommandBufferBeginInfo beginInfo{
			.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
			.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT
		};
		vkBeginCommandBuffer(commandBuffer, &beginInfo);

		VkRenderingAttachmentInfo imageAttachment{
			.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
			.imageView = VulkanSwapchainManager::gImageViews[imageIndex],
			.imageLayout = VK_IMAGE_LAYOUT_GENERAL,
			.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
			.storeOp = VK_ATTACHMENT_STORE_OP_STORE,
			.clearValue = VkClearValue{VkClearColorValue{0.2f, 0.2f, 0.2f, 1.0f}}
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
		vkEndCommandBuffer(commandBuffer);
	}
}