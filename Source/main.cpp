#include <iostream>
#include "Glfw/Managers/GlfwWindowManager.h"
#include "Vulkan/Managers/VulkanInstanceManager.h"
#include "Vulkan/Managers/VulkanSurfaceManager.h"
#include "Vulkan/Managers/VulkanPhysicalDeviceManager.h"
#include "Vulkan/Managers/VulkanDeviceManager.h"
#include "Vulkan/Managers/VulkanSwapchainManager.h"
#include "Gui/Managers/ImGuiDescriptorPoolManager.h"
#include "Gui/Managers/ImGuiManager.h"
#include "Gui/DrawGui.h"
#include "Engine/Engine.h"
#include "Engine/EngineSync.h"
#include "Engine/EngineCommandBuffers.h"
#include "Analysis/Analysis.h"
#include "Utility/FileWriteUtil.h"
#include "Utility/FileReadUtil.h"

int main() {
	// Backend
    GlfwWindowManager::Init();
	VulkanInstanceManager::Init();
	VulkanSurfaceManager::Init();
	VulkanPhysicalDeviceManager::Init();
	VulkanDeviceManager::Init();
	VulkanSwapchainManager::Init();

	// Gui
	ImGuiDescriptorPoolManager::Init();
	ImGuiManager::Init();

	// Engine
	EngineSync::Init();
	EngineCommandBuffers::Init();

	Analysis::Analyze();

	Engine::Run();

	// Cleanup
	EngineCommandBuffers::Clean();
	EngineSync::Clean();

	ImGuiManager::Clean();
	ImGuiDescriptorPoolManager::Clean();

	VulkanSwapchainManager::Clean();
	VulkanDeviceManager::Clean();
	VulkanSurfaceManager::Clean();
	VulkanInstanceManager::Clean();
	GlfwWindowManager::Clean();
}