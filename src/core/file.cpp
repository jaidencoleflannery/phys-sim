#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

namespace file {

	bool read_file(const std::string &path, std::string *string_buffer) {
		std::ifstream file(path);
		if(!file.is_open()) {
			std::cout << "Failure, could not open file: " << path << std::endl;
			return false;
		}

		std::stringstream buffer;
		buffer << file.rdbuf();
		*string_buffer = buffer.str();

		return true;
	}

}

