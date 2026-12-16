#ifndef ROBOT_LAB_GAME_SETTINGS_H_
#define ROBOT_LAB_GAME_SETTINGS_H_

#include <string>

#include "difficulty.h"
#include "game_mode.h"

class GameSettings {
public:
	GameSettings(GameMode mode, const Difficulty& difficulty, unsigned int seed);

	GameMode mode() const;
	const Difficulty& difficulty() const;
	unsigned int seed() const;

	std::string ModeName() const;

	unsigned int LevelSeed(int level_index) const;

private:
	static constexpr unsigned int kLevelSeedStep = 7919;

	GameMode mode_;
	Difficulty difficulty_;
	unsigned int seed_;
};

#endif
