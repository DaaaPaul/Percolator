#pragma once

#include "ImGUI/imgui.h"
#include "ImGUI/imgui_internal.h"
#include <vector>
#include "DrawGui.h"
#include <functional>

namespace DrawGuiTools {
	struct TextBox {
		const static size_t MAX_TEXT_BUFFERS = DrawGui::TEXT_BOXES_COUNT;
		static std::vector<std::vector<char>> textBuffers;
		static uint32_t textBufferIndex;

		std::vector<char> *const pTextBuffer{};
		std::function<void(std::vector<char> *const)> drawFunction{};
		std::function<void(std::vector<char> *const)> endFunction{};

		explicit TextBox(const char* loadPath, std::function<void(std::vector<char> *const)> drawFunction, size_t bufferSize, std::function<void(std::vector<char> *const)> endFunction);
		explicit TextBox(std::function<void(std::vector<char> *const)> drawFunction, size_t bufferSize);

		void draw() const;
		void end() const;
	};

	void SeparatorText(float fontSize, const char* label);
	void InputText(float fontSize, const char* label, char* pBuffer, size_t bufferSize);
	void InputTextFill(char* pBuffer, size_t bufferSize);
}