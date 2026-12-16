#include "config_file_reader.h"

#include <fstream>

std::vector<std::string> ConfigFileReader::ReadMeaningfulLines(
		const std::string& path) const {
	std::vector<std::string> lines;
	std::ifstream file(path);
	std::string raw_line;
	while (std::getline(file, raw_line)) {
		const std::string line = Trim(raw_line);
		if (!line.empty() && line[0] != '#') {
			lines.push_back(line);
		}
	}
	return lines;
}

std::string ConfigFileReader::Trim(const std::string& text) const {
	const std::string spaces = " \t\r\n";
	const std::size_t first = text.find_first_not_of(spaces);
	if (first == std::string::npos) {
		return "";
	}
	const std::size_t last = text.find_last_not_of(spaces);
	return text.substr(first, last - first + 1);
}
