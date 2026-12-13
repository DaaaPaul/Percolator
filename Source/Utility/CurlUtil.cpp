#include "CurlUtil.h"
#include <string>
#include <cassert>

namespace CurlUtil {
	CURL* pCurlHandle = nullptr;
	std::string dataBuffer;

	static size_t CurlCallback(char* pFetched, size_t size, size_t dataSize, void *pData) {
		reinterpret_cast<std::string*>(pData)->append(pFetched, size * dataSize);

		return size * dataSize;
	}

	static void Init() {
		if(!pCurlHandle) {
			curl_global_init(CURL_GLOBAL_DEFAULT);
			pCurlHandle = curl_easy_init();

			curl_easy_setopt(pCurlHandle, CURLOPT_WRITEFUNCTION, &CurlCallback);
			curl_easy_setopt(pCurlHandle, CURLOPT_WRITEDATA, &dataBuffer);
		}
	}

	void CurlFromUrl(const char* url) {
		Init();

		curl_easy_setopt(pCurlHandle, CURLOPT_URL, url);

		CURLcode resultCode = curl_easy_perform(pCurlHandle);
		
		if(resultCode != CURLE_OK) {
			assert(false && "CurlFromUrl: resultCode != CURLE_OK");
		}
	}

	const std::string* GetDataPointer() {
		return &dataBuffer;
	}

	void ClearData() {
		dataBuffer.clear();
	}

	struct Cleaner {
		~Cleaner() {
			if(pCurlHandle) {
				curl_easy_cleanup(pCurlHandle);
				curl_global_cleanup();
			}
		}
	};
	Cleaner cleaner;
}