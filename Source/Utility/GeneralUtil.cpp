#include "GeneralUtil.h"
#include <sstream>
#include <string>

namespace GeneralUtil {
	std::vector<std::string> split(const std::string* STRING, char delimiter) {
        std::vector<std::string> tokens;
        std::stringstream stream(*STRING);
        
        std::string token;
        while(std::getline(stream, token, delimiter)) {
            tokens.push_back(token);
        }

        return tokens;
    }
}