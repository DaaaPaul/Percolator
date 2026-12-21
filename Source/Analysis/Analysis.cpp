#include "Analysis.h"
#include "Utility/CurlUtil.h"
#include "Utility/JsonUtil.h"
#include "Utility/GeneralUtil.h"
#include <iostream>
#include <chrono>
#include <vector>

namespace Analysis {
	const std::string FMP_PREFIX = "https://financialmodelingprep.com/stable/";
	const std::string API_KEY_ENDING = "&apikey=DoOtyn7KTrdkt1PamL87xkqYb8LlFPf1";

	static std::string GetFmpUrl(const char* endpoint) {
		return FMP_PREFIX + endpoint + API_KEY_ENDING;
	}

	void Analyze(const char* symbolsText) {
		const std::string SYMBOLS_TEXT_STR(symbolsText);
		const std::vector<std::string> SYMBOLS(GeneralUtil::split(&SYMBOLS_TEXT_STR, '\n'));
		
		const std::string FMP_ENDPOINT("historical-price-eod/full?symbol=");

		for(int i = 0; i < SYMBOLS.size(); ++i) {
			CurlUtil::ClearData();

			const std::string UNIQUE = FMP_ENDPOINT + SYMBOLS[i];
			const std::string URL = GetFmpUrl(UNIQUE.c_str());
			CurlUtil::CurlFromUrl(URL.c_str());

			const Json::Value ROOT = JsonUtil::GetRoot(CurlUtil::GetDataPointer());
			
			double thirtyDaySum = 0.0;
			for(int i = 0; i < 5; ++i) {
				thirtyDaySum += ROOT[i]["close"].asDouble();
			}
			std::cout << "------------------------------\n";
			std::cout << SYMBOLS[i] << ": " << thirtyDaySum / 5 << '\n';
			std::cout << "------------------------------\n";
		}

		// market cap >= 10B
		// 30 day moving average >= price
	}
}