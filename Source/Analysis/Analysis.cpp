#include "Analysis.h"
#include <vector>
#include "Utility/CurlUtil.h"
#include <iostream>
#include "Utility/JsonUtil.h"
#include <chrono>

namespace Analysis {
	const std::string FMP_PREFIX = "https://financialmodelingprep.com/stable/";
	const std::string API_KEY_ENDING = "&apikey=DoOtyn7KTrdkt1PamL87xkqYb8LlFPf1";

	static std::string GetFmpUrl(const char* endpoint) {
		return FMP_PREFIX + endpoint + API_KEY_ENDING;
	}

	void Analyze() {
		std::string applHistory = GetFmpUrl("historical-price-eod/full?symbol=AAPL");

		const std::string* pData = CurlUtil::GetDataPointer();

		auto start = std::chrono::system_clock::now();

		CurlUtil::CurlFromUrl(applHistory.c_str());

		auto end = std::chrono::system_clock::now();
		double seconds = std::chrono::duration<double>(end - start).count();
		std::cout << "------------------------------\n";
		std::cout << seconds << "s\n";
		std::cout << "------------------------------\n";

		Json::Value root = JsonUtil::GetRoot(pData);

		double thirtyDaySum = 0.0;
		for(int i = 0; i < 5; ++i) {
			thirtyDaySum += root[i]["close"].asDouble();
		}
		std::cout << "------------------------------\n";
		std::cout << thirtyDaySum / 5 << '\n';
		std::cout << "------------------------------\n";

		// market cap >= 10B
		// 30 day moving average >= price
	}
}