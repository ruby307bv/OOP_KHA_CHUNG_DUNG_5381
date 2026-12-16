#include "game_settings.h"

GameSettings::GameSettings(GameMode mode, const Difficulty& difficulty,
		unsigned int seed)
		: mode_(mode), difficulty_(difficulty), seed_(seed) {
}

GameMode GameSettings::mode() const {
	return mode_;
}

const Difficulty& GameSettings::difficulty() const {
	return difficulty_;
}

unsigned int GameSettings::seed() const {
	return seed_;
}

std::string GameSettings::ModeName() const {
	switch (mode_) {
		case GameMode::kFixedLevels:
			return "Fixed levels";
		case GameMode::kRandomLevels:
			return "Random levels";
		case GameMode::kEndless:
			return "Endless";
	}
	return "";
}

unsigned int GameSettings::LevelSeed(int level_index) const {
	return seed_ + static_cast<unsigned int>(level_index) * kLevelSeedStep;
}
