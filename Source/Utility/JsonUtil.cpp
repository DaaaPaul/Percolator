#include "JsonUtil.h"
#include <cassert>
#include <iostream>

namespace JsonUtil {
	Json::Value GetRoot(const std::string* pSTRING) {
		// std::cout << "GetRoot: ";
		// std::cout << *pSTRING << '\n';

		Json::Value root;
		std::string error;
		std::istringstream stringStream(*pSTRING);

		if(!Json::parseFromStream(Json::CharReaderBuilder{}, stringStream, &root, &error)) {
			assert(false && error.c_str());
		}

		return root;
	}
}