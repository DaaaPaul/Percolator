#pragma once

#include <curl/curl.h>
#include <string>

namespace CurlUtil {
	void CurlFromUrl(const char* url);
	const std::string* GetDataPointer();
	void ClearData();
}