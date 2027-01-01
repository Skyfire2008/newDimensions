#include "util.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace util {

std::string readFile(const std::string& path) {
	std::ifstream file(path);

	if (!file.is_open()) {
		throw std::runtime_error("Could not open file " + path);
	}

	std::stringstream buf;
	buf << file.rdbuf();
	return buf.str();
}

} // namespace util