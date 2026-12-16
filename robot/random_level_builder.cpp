#include "random_level_builder.h"

#include <algorithm>
#include <string>

#include "cell.h"
#include "cell_status_generator.h"
#include "difficulty.h"
#include "game_field.h"
#include "level.h"
#include "random_generator.h"
#include "robot.h"
#include "robot_factory.h"
#include "team.h"

RandomLevelBuilder::RandomLevelBuilder(bool endless) : endless_(endless) {
}

std::unique_ptr<Level> RandomLevelBuilder::Build(int level_index,
		const Robot& player, unsigned int seed,
		const Difficulty& difficulty) const {
	RandomGenerator random(seed);
	GameField field = BuildTerrain(level_index, random);

	const int one_percent = std::min(
			CellStatusGenerator::kDefaultOneStatusPercent +
					kStatusPercentStep * level_index,
			kMaxOneStatusPercent);
	const int two_percent = std::min(
			CellStatusGenerator::kDefaultTwoStatusesPercent + level_index,
			kMaxTwoStatusesPercent);
	CellStatusGenerator(one_percent, two_percent).Populate(field, random);

	const Position start(1, field.height() / 2);
	auto level = std::make_unique<Level>(std::move(field), player, start, seed,
			difficulty);
	level->AddAlly(Robot("Buddy", Team::kRed, 100, 40, 10, 10, 30, 1, 3),
			Position(start.column(), start.row() - 1));
	AddEnemies(*level, level_index, difficulty, random);
	AddFactories(*level, level_index, difficulty, random);
	level->SetTurnLimit(kBaseTurnLimit + kTurnsPerLevel * level_index);
	return level;
}

GameField RandomLevelBuilder::BuildTerrain(int level_index,
		RandomGenerator& random) const {
	const int width = std::min(kBaseWidth + level_index, Level::kMaxWidth);
	const int height = std::min(kBaseHeight + level_index / 2, Level::kMaxHeight);
	GameField field(width, height);
	for (int row = 0; row < height; ++row) {
		for (int column = kSafeColumns; column < width; ++column) {
			const int roll = random.NextInt(1, 100);
			if (roll <= kWallPercent) {
				field.SetPassable(column, row, false);
			} else if (roll <= kWallPercent + kSlowPercent) {
				field.SetTraversalDifficulty(column, row, random.NextInt(2, 4));
			}
		}
	}
	return field;
}

void RandomLevelBuilder::AddEnemies(Level& level, int level_index,
		const Difficulty& difficulty, RandomGenerator& random) const {
	const Robot crusher("Crusher", Team::kBlue, 50, 30, 8, 5, 30, 2, 3);
	const int count = std::min(1 + level_index, kMaxEnemies);
	for (int index = 0; index < count; ++index) {
		const std::optional<Position> cell = FindFreeCell(level, random);
		if (cell.has_value()) {
			level.AddEnemy(CreateEnemy(crusher, level_index, difficulty), *cell);
		}
	}
}

void RandomLevelBuilder::AddFactories(Level& level, int level_index,
		const Difficulty& difficulty, RandomGenerator& random) const {
	const Robot drone("Drone", Team::kBlue, 20, 20, 5, 5, 30, 4, 3);
	factory_placer_.Place(level, FactoryCount(level_index, difficulty),
			kFactoryInterval, CreateEnemy(drone, level_index, difficulty), random);
}

int RandomLevelBuilder::FactoryCount(int level_index,
		const Difficulty& difficulty) const {
	int count = level_index >= kFactoryFirstLevel ? 1 : 0;
	count += difficulty.ExtraFactoryCount();
	if (endless_) {
		count += level_index / kEndlessLevelsPerFactory;
	}
	return std::min(count, kMaxFactories);
}

Robot RandomLevelBuilder::CreateEnemy(const Robot& base, int level_index,
		const Difficulty& difficulty) const {
	Robot enemy = base;
	while (enemy.rank() < level_index + 1) {
		const Experience& experience = enemy.experience();
		enemy.GainExperience(
				experience.required_for_next_rank() - experience.current());
	}
	difficulty.Strengthen(enemy);
	return enemy;
}

std::optional<Position> RandomLevelBuilder::FindFreeCell(const Level& level,
		RandomGenerator& random) const {
	const GameField& field = level.field();
	for (int attempt = 0; attempt < kMaxPlacementTries; ++attempt) {
		const Position cell(random.NextInt(field.width() / 2, field.width() - 1),
				random.NextInt(0, field.height() - 1));
		if (field.CellAt(cell.column(), cell.row()).IsFree()) {
			return cell;
		}
	}
	return std::nullopt;
}
