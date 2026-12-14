#include "FileWriteUtil.h"
#include <fstream>
#include <cassert>

namespace FileWriteUtil {
	void Write(const char* path, const std::string* pCONTENTS) {
		std::ofstream file(path);

		if(!file) {
			assert(false && "FileWriteUtil::Write: file write failed!");
		}

		file << *pCONTENTS;

		file.close();
	}
}