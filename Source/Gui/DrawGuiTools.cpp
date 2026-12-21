#include "DrawGuiTools.h"

namespace DrawGuiTools {
	constexpr uint32_t MAX_TEXT_BUFFERS = 15;

	std::vector<std::vector<char>> TextBox::textBuffers(MAX_TEXT_BUFFERS);
	uint32_t TextBox::textBufferIndex = 0;

	TextBox::TextBox(std::function<void(std::vector<char> *const)> drawFunction, size_t bufferSize, std::function<void(std::vector<char> *const)> endFunction) :
		pTextBuffer{ &textBuffers[textBufferIndex++] },
		drawFunction(drawFunction),
		endFunction(endFunction) {
		
		pTextBuffer->resize(bufferSize);
	}

	TextBox::TextBox(std::function<void(std::vector<char>*)> drawFunction, size_t bufferSize) : 
		TextBox(drawFunction, bufferSize, {}) {

	}

	void TextBox::draw() const {
		drawFunction(pTextBuffer);
	}

	TextBox::~TextBox() {
		if(endFunction) {
			endFunction(pTextBuffer);
		}
	}

	void SeparatorText(float fontSize, const char* label) {
		ImGui::PushFont(nullptr, fontSize);
		ImGui::SeparatorText(label);
		ImGui::PopFont();
	}

	void InputText(float fontSize, const char* label, char* pBuffer, size_t bufferSize) {
		ImGui::PushFont(nullptr, fontSize);
		ImGui::Text(label);
		ImGui::PopFont();
		ImGui::SameLine();
		ImGui::InputText("##", pBuffer, bufferSize);
	}

	void InputTextFill(char* pBuffer, size_t bufferSize) {
		ImGui::InputTextMultiline("##", pBuffer, bufferSize, ImGui::GetContentRegionAvail());
	}
}