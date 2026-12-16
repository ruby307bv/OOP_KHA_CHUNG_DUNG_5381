#include "endless_levels.h"

#include "level.h"

EndlessLevels::EndlessLevels() : builder_(true) {
}

std::unique_ptr<Level> EndlessLevels::CreateLevel(int level_index,
		const Robot& player, unsigned int seed,
		const Difficulty& difficulty) const {
	return builder_.Build(level_index, player, seed, difficulty);
}

std::optional<int> EndlessLevels::LevelCount() const {
	return std::nullopt;
}
