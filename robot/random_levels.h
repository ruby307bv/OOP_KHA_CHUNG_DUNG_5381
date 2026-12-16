#ifndef ROBOT_LAB_RANDOM_LEVELS_H_
#define ROBOT_LAB_RANDOM_LEVELS_H_

#include <memory>
#include <optional>

#include "level.h"
#include "random_level_builder.h"

class Difficulty;
class Robot;

template <int kLevelCount>
class RandomLevels {
public:
	static_assert(kLevelCount > 0, "There must be at least one level");

	RandomLevels() : builder_(false) {
	}

	std::unique_ptr<Level> CreateLevel(int level_index, const Robot& player,
			unsigned int seed, const Difficulty& difficulty) const {
		return builder_.Build(level_index, player, seed, difficulty);
	}

	std::optional<int> LevelCount() const {
		return kLevelCount;
	}

private:
	RandomLevelBuilder builder_;
};

#endif
