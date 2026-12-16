#ifndef ROBOT_LAB_CONFIG_FILE_READER_H_
#define ROBOT_LAB_CONFIG_FILE_READER_H_

#include <string>
#include <vector>

class ConfigFileReader {
public:
	std::vector<std::string> ReadMeaningfulLines(const std::string& path) const;

	std::string Trim(const std::string& text) const;
};

#endif
