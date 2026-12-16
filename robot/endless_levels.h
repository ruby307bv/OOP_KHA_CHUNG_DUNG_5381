#ifndef ROBOT_LAB_ENDLESS_LEVELS_H_
#define ROBOT_LAB_ENDLESS_LEVELS_H_

#include <memory>
#include <optional>

#include "random_level_builder.h"

class Difficulty;
class Level;
class Robot;

class EndlessLevels {
public:
	EndlessLevels();

	std::unique_ptr<Level> CreateLevel(int level_index, const Robot& player,
			unsigned int seed, const Difficulty& difficulty) const;

	std::optional<int> LevelCount() const;

private:
	RandomLevelBuilder builder_;
};

#endif
