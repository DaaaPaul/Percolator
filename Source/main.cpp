#include <iostream>
#include "Glfw/Managers/GlfwWindowManager.h"
#include "Vulkan/Managers/VulkanInstanceManager.h"
#include "Vulkan/Managers/VulkanSurfaceManager.h"
#include "Vulkan/Managers/VulkanPhysicalDeviceManager.h"
#include "Vulkan/Managers/VulkanDeviceManager.h"
#include "Vulkan/Managers/VulkanSwapchainManager.h"
#include "Gui/Managers/ImGuiDescriptorPoolManager.h"
#include "Gui/Managers/ImGuiManager.h"
#include "Engine/Engine.h"
#include "Engine/EngineSync.h"
#include "Engine/EngineCommandBuffers.h"

int main() {
	// Backend
    GlfwWindowManager::InitCalled initGlfwWindowCalled = GlfwWindowManager::Init();
	VulkanInstanceManager::Init();
	VulkanSurfaceManager::Init(initGlfwWindowCalled);
	VulkanPhysicalDeviceManager::Init();
	VulkanDeviceManager::Init();
	VulkanSwapchainManager::Init();

	// Gui
	ImGuiDescriptorPoolManager::Init();
	ImGuiManager::Init();

	// Engine
	EngineSync::Init();
	EngineCommandBuffers::Init();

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