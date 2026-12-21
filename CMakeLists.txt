cmake_minimum_required(VERSION 3.36)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

project(Percolator)

set(CMAKE_CXX_STANDARD 20)
set(CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/CMake)

find_package(Vulkan REQUIRED)
find_package(GLFW3 MODULE REQUIRED)
find_package(CURL REQUIRED)
find_package(jsoncpp REQUIRED)
if(APPLE)
    find_library(COCOA Cocoa)
    find_library(IOKIT IOKit)
    find_library(CORE_FOUNDATION CoreFoundation)
    find_library(QUARTZ_CORE QuartzCore)
endif()

add_executable(Percolator)

set(PERCOLATOR_SOURCE
	Vendor/ImGUI/imconfig.h
	Vendor/ImGUI/imgui.h
	Vendor/ImGUI/imgui_internal.h
	Vendor/ImGUI/imstb_rectpack.h
	Vendor/ImGUI/imstb_textedit.h
	Vendor/ImGUI/imstb_truetype.h
	Vendor/ImGUI/imgui.cpp
	Vendor/ImGUI/imgui_demo.cpp
	Vendor/ImGUI/imgui_draw.cpp
	Vendor/ImGUI/imgui_tables.cpp
	Vendor/ImGUI/imgui_widgets.cpp
	Vendor/ImGUI/imgui_impl_glfw.h
	Vendor/ImGUI/imgui_impl_glfw.cpp
	Vendor/ImGUI/imgui_impl_vulkan.h
	Vendor/ImGUI/imgui_impl_vulkan.cpp

    Source/main.cpp

	Source/Analysis/Analysis.cpp
	Source/Analysis/Analysis.h

	Source/Engine/Engine.cpp
	Source/Engine/Engine.h
	Source/Engine/EngineFramesInFlight.cpp
	Source/Engine/EngineFramesInFlight.h
	Source/Engine/EngineCommandBuffers.cpp
	Source/Engine/EngineCommandBuffers.h
	Source/Engine/EngineSync.cpp
	Source/Engine/EngineSync.h

	Source/Gui/Managers/ImGuiManager.cpp
	Source/Gui/Managers/ImGuiManager.h
	Source/Gui/Managers/ImGuiDescriptorPoolManager.cpp
	Source/Gui/Managers/ImGuiDescriptorPoolManager.h
	Source/Gui/DrawGuiTools.cpp
	Source/Gui/DrawGuiTools.h
	Source/Gui/DrawGui.cpp
	Source/Gui/DrawGui.h

	Source/Vulkan/Managers/VulkanInstanceManager.cpp
	Source/Vulkan/Managers/VulkanInstanceManager.h
	Source/Vulkan/Managers/VulkanSurfaceManager.cpp
	Source/Vulkan/Managers/VulkanSurfaceManager.h
	Source/Vulkan/Managers/VulkanPhysicalDeviceManager.cpp
	Source/Vulkan/Managers/VulkanPhysicalDeviceManager.h
	Source/Vulkan/Managers/VulkanDeviceManager.cpp
	Source/Vulkan/Managers/VulkanDeviceManager.h
	Source/Vulkan/Managers/VulkanSwapchainManager.cpp
	Source/Vulkan/Managers/VulkanSwapchainManager.h

	Source/Glfw/Managers/GlfwWindowManager.cpp
	Source/Glfw/Managers/GlfwWindowManager.h

	Source/Utility/CurlUtil.cpp
	Source/Utility/CurlUtil.h
	Source/Utility/FileWriteUtil.cpp
	Source/Utility/FileWriteUtil.h
	Source/Utility/FileReadUtil.cpp
	Source/Utility/FileReadUtil.h
	Source/Utility/GeneralUtil.cpp
	Source/Utility/GeneralUtil.h
	Source/Utility/JsonUtil.cpp
	Source/Utility/JsonUtil.h
	Source/Utility/VulkanUtil.h

	CMake/FindGLFW3.cmake

	.gitignore
)
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${PERCOLATOR_SOURCE})

target_sources(Percolator PRIVATE 
    ${PERCOLATOR_SOURCE}
)
target_link_libraries(Percolator PRIVATE
    ${GLFW3_LIBRARY}
	${CURL_LIBRARIES}
	jsoncpp_lib
    Vulkan::Vulkan
    $<$<PLATFORM_ID:Darwin>:${COCOA}>
    $<$<PLATFORM_ID:Darwin>:${IOKIT}>
    $<$<PLATFORM_ID:Darwin>:${CORE_FOUNDATION}>
    $<$<PLATFORM_ID:Darwin>:${QUARTZ_CORE}>
)
target_include_directories(Percolator PRIVATE
    ${GLFW3_INCLUDE_DIR}
	${CURL_INCLUDE_DIRS}
	Source
	Vendor
)

set(ADDRESS_SANITIZER OFF)
if(ADDRESS_SANITIZER)
	target_compile_options(Percolator PRIVATE 
		$<$<CXX_COMPILER_ID:MSVC>:/fsanitize=address /Zi>
		$<$<CXX_COMPILER_ID:MSVC>:/fsanitize=fuzzer>
	)
endif()

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT Percolator)