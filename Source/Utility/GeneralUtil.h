#pragma once

#include <vector>
#include <string>

#define DEFINE_CALLED(funcName) \
	class funcName##Called { \
		funcName##Called() = default; \
		friend funcName##Called funcName(); \
	};

namespace GeneralUtil {
	std::vector<std::string> split(const std::string* STRING, char delimiter);
}