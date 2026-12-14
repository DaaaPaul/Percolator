#include "JsonUtil.h"
#include <cassert>

namespace JsonUtil {
	Json::Value GetRoot(const std::string* pSTRING) {
		Json::Value root;
		std::string error;
		std::istringstream stringStream(*pSTRING);

		if(!Json::parseFromStream(Json::CharReaderBuilder{}, stringStream, &root, &error)) {
			assert(false && error.c_str());
		}

		return root;
	}
}