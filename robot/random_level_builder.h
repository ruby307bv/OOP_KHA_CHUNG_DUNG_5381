#ifndef ROBOT_LAB_RANDOM_LEVEL_BUILDER_H_
#define ROBOT_LAB_RANDOM_LEVEL_BUILDER_H_

#include <memory>
#include <optional>

#include "factory_placer.h"
#include "position.h"

class Difficulty;
class GameField;
class Level;
class RandomGenerator;
class Robot;

class RandomLevelBuilder {
public:
	explicit RandomLevelBuilder(bool endless);

	std::unique_ptr<Level> Build(int level_index, const Robot& player,
			unsigned int seed, const Difficulty& difficulty) const;

private:
	static constexpr int kBaseWidth = 10;
	static constexpr int kBaseHeight = 7;
	static constexpr int kWallPercent = 8;
	static constexpr int kSlowPercent = 10;
	static constexpr int kSafeColumns = 3;
	static constexpr int kMaxEnemies = 5;
	static constexpr int kBaseTurnLimit = 20;
	static constexpr int kTurnsPerLevel = 5;
	static constexpr int kStatusPercentStep = 2;
	static constexpr int kMaxOneStatusPercent = 16;
	static constexpr int kMaxTwoStatusesPercent = 5;
	static constexpr int kFactoryFirstLevel = 1;
	static constexpr int kEndlessLevelsPerFactory = 2;
	static constexpr int kMaxFactories = 4;
	static constexpr int kFactoryInterval = 6;
	static constexpr int kMaxPlacementTries = 500;

	GameField BuildTerrain(int level_index, RandomGenerator& random) const;
	void AddEnemies(Level& level, int level_index, const Difficulty& difficulty,
			RandomGenerator& random) const;
	void AddFactories(Level& level, int level_index,
			const Difficulty& difficulty, RandomGenerator& random) const;
	int FactoryCount(int level_index, const Difficulty& difficulty) const;

	Robot CreateEnemy(const Robot& base, int level_index,
			const Difficulty& difficulty) const;

	std::optional<Position> FindFreeCell(const Level& level,
			RandomGenerator& random) const;

	bool endless_;
	FactoryPlacer factory_placer_;
};

#endif
