#include "FileReadUtil.h"
#include <fstream>
#include <cassert>

namespace FileReadUtil {
	std::string Read(const char* path) {
		std::ifstream file(path);

		if(!file) {
			assert(false && "FileReadUtil::Read: file read failed!");
		}

		std::string contents;

		std::string line;
		while(std::getline(file, line)) {
			contents.append(line);
			contents.append("\n");
		}

		file.close();

		return contents;
	}
}