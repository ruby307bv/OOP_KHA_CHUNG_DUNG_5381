#ifndef ROBOT_LAB_LOADED_GAME_H_
#define ROBOT_LAB_LOADED_GAME_H_

#include <memory>

#include "game_settings.h"
#include "level.h"

class LoadedGame {
public:
	LoadedGame(const GameSettings& settings, int level_index,
			std::unique_ptr<Level> level);

	const GameSettings& settings() const;
	int level_index() const;

	std::unique_ptr<Level> TakeLevel();

private:
	GameSettings settings_;
	int level_index_;
	std::unique_ptr<Level> level_;
};

#endif
