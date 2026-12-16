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
		std::function<void(std::vector<char>*)> drawFunction{};

		explicit TextBox(std::function<void(std::vector<char>*)> drawFunction, size_t bufferSize);
		void draw() const;
	};

	void SeparatorText(float fontSize, const char* label);
	void InputText(float fontSize, const char* label, char* pBuffer, size_t bufferSize);
	void InputTextFill(char* pBuffer, size_t bufferSize);
}