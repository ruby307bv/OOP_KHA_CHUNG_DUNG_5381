#ifndef ROBOT_LAB_GAME_H_
#define ROBOT_LAB_GAME_H_

#include <memory>
#include <optional>
#include <utility>

#include "game_session.h"
#include "game_settings.h"
#include "level.h"

class Robot;

template <typename LevelGenerator>
class Game : public GameSession {
public:
	Game(const GameSettings& settings, LevelGenerator generator)
			: GameSession(settings), generator_(std::move(generator)) {
	}

	std::optional<int> LevelCount() const override {
		return generator_.LevelCount();
	}

private:
	std::unique_ptr<Level> CreateLevel(int level_index,
			const Robot& player) const override {
		return generator_.CreateLevel(level_index, player,
				settings().LevelSeed(level_index), settings().difficulty());
	}

	LevelGenerator generator_;
};

#endif
