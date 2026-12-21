#pragma once

#include "ImGUI/imgui.h"
#include "ImGUI/imgui_internal.h"
#include <vector>
#include <functional>

namespace DrawGuiTools {
	struct TextBox {
		static std::vector<std::vector<char>> textBuffers;
		static uint32_t textBufferIndex;

		std::vector<char> *const pTextBuffer{};
		std::function<void(std::vector<char> *const)> drawFunction{};
		std::function<void(std::vector<char> *const)> endFunction{};

		explicit TextBox(std::function<void(std::vector<char> *const)> drawFunction, size_t bufferSize, std::function<void(std::vector<char> *const)> endFunction);
		explicit TextBox(std::function<void(std::vector<char> *const)> drawFunction, size_t bufferSize);
		void draw() const;

		~TextBox();
	};

	void SeparatorText(float fontSize, const char* label);
	void InputText(float fontSize, const char* label, char* pBuffer, size_t bufferSize);
	void InputTextFill(char* pBuffer, size_t bufferSize);
}