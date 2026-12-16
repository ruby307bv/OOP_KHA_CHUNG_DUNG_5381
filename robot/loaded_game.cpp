#include "loaded_game.h"

#include <stdexcept>
#include <utility>

LoadedGame::LoadedGame(const GameSettings& settings, int level_index,
		std::unique_ptr<Level> level)
		: settings_(settings), level_index_(level_index), level_(std::move(level)) {
	if (level_ == nullptr || level_index < 0) {
		throw std::invalid_argument("Loaded game needs a level");
	}
}

const GameSettings& LoadedGame::settings() const {
	return settings_;
}

int LoadedGame::level_index() const {
	return level_index_;
}

std::unique_ptr<Level> LoadedGame::TakeLevel() {
	if (level_ == nullptr) {
		throw std::logic_error("The level was already taken");
	}
	return std::move(level_);
}
