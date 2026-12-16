#ifndef ROBOT_LAB_FIXED_LEVELS_H_
#define ROBOT_LAB_FIXED_LEVELS_H_

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "level_file_parser.h"

class Difficulty;
class Level;
class Robot;

class FixedLevels {
public:
	explicit FixedLevels(const std::string& path);

	std::unique_ptr<Level> CreateLevel(int level_index, const Robot& player,
			unsigned int seed, const Difficulty& difficulty) const;

	std::optional<int> LevelCount() const;

private:
	void SplitIntoLevels(const std::vector<std::string>& lines);
	void ValidateLevels(const std::string& path) const;

	LevelFileParser parser_;
	std::vector<std::vector<std::string>> levels_;
};

#endif
