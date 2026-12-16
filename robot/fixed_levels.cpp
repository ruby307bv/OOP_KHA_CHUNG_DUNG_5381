#include "fixed_levels.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

#include "difficulty.h"
#include "level.h"
#include "robot.h"
#include "team.h"

FixedLevels::FixedLevels(const std::string& path) {
	std::ifstream file(path);
	if (!file) {
		throw std::runtime_error("cannot open levels file '" + path + "'");
	}
	std::vector<std::string> lines;
	std::string line;
	while (std::getline(file, line)) {
		lines.push_back(line);
	}
	SplitIntoLevels(lines);
	if (levels_.empty()) {
		throw std::runtime_error("levels file '" + path + "' has no levels");
	}
	ValidateLevels(path);
}

std::unique_ptr<Level> FixedLevels::CreateLevel(int level_index,
		const Robot& player, unsigned int seed,
		const Difficulty& difficulty) const {
	if (level_index < 0 || level_index >= static_cast<int>(levels_.size())) {
		throw std::out_of_range("There is no level with this number");
	}
	return parser_.Parse(levels_[level_index], player, seed, difficulty);
}

std::optional<int> FixedLevels::LevelCount() const {
	return static_cast<int>(levels_.size());
}

void FixedLevels::SplitIntoLevels(const std::vector<std::string>& lines) {
	bool inside = false;
	for (const std::string& line : lines) {
		std::istringstream stream(line);
		std::string keyword;
		stream >> keyword;
		if (!inside && keyword == "level") {
			inside = true;
			levels_.emplace_back();
		} else if (inside && keyword == "end") {
			inside = false;
		} else if (inside) {
			levels_.back().push_back(line);
		}
	}
	if (inside) {
		throw std::runtime_error("the last level has no 'end' line");
	}
}

void FixedLevels::ValidateLevels(const std::string& path) const {
	const Robot probe("Probe", Team::kRed, 100, 60, 25, 15, 30, 3, 4);
	const Difficulty difficulty(DifficultyLevel::kNormal,
			std::vector<DifficultyModifier>());
	for (std::size_t index = 0; index < levels_.size(); ++index) {
		try {
			parser_.Parse(levels_[index], probe, 0, difficulty);
		} catch (const std::exception& error) {
			throw std::runtime_error("levels file '" + path + "', level " +
					std::to_string(index + 1) + ": " + error.what());
		}
	}
}
