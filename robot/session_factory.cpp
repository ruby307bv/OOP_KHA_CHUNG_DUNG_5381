#include "session_factory.h"

#include "endless_levels.h"
#include "fixed_levels.h"
#include "game.h"
#include "random_levels.h"

SessionFactory::SessionFactory(const std::string& levels_path)
		: levels_path_(levels_path) {
}

std::unique_ptr<GameSession> SessionFactory::Create(
		const GameSettings& settings) const {
	switch (settings.mode()) {
		case GameMode::kFixedLevels:
			return std::make_unique<Game<FixedLevels>>(settings,
					FixedLevels(levels_path_));
		case GameMode::kRandomLevels:
			return std::make_unique<Game<RandomLevels<kRandomLevelCount>>>(settings,
					RandomLevels<kRandomLevelCount>());
		case GameMode::kEndless:
			return std::make_unique<Game<EndlessLevels>>(settings, EndlessLevels());
	}
	return nullptr;
}
