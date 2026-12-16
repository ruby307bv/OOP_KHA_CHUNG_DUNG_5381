#include "factory_placer.h"

#include "cell.h"
#include "game_field.h"
#include "level.h"
#include "random_generator.h"
#include "robot.h"
#include "robot_factory.h"

int FactoryPlacer::Place(Level& level, int count, int spawn_interval,
		const Robot& blueprint, RandomGenerator& random) const {
	int placed = 0;
	for (int index = 0; index < count; ++index) {
		if (PlaceOne(level, spawn_interval, blueprint, random)) {
			++placed;
		}
	}
	return placed;
}

bool FactoryPlacer::PlaceOne(Level& level, int spawn_interval,
		const Robot& blueprint, RandomGenerator& random) const {
	const GameField& field = level.field();
	if (field.width() / 2 > field.width() - RobotFactory::kSize) {
		return false;
	}
	for (int attempt = 0; attempt < kMaxPlacementTries; ++attempt) {
		const Position top_left(
				random.NextInt(field.width() / 2, field.width() - RobotFactory::kSize),
				random.NextInt(0, field.height() - RobotFactory::kSize));
		if (CanHoldFactory(level, top_left)) {
			level.AddFactory(RobotFactory(top_left, spawn_interval, blueprint));
			return true;
		}
	}
	return false;
}

bool FactoryPlacer::CanHoldFactory(const Level& level,
		Position top_left) const {
	const GameField& field = level.field();
	for (int row = top_left.row(); row < top_left.row() + RobotFactory::kSize;
			++row) {
		for (int column = top_left.column();
				column < top_left.column() + RobotFactory::kSize; ++column) {
			const Cell& cell = field.CellAt(column, row);
			if (!cell.IsFree() || cell.HasStatuses() || cell.HasFactory()) {
				return false;
			}
		}
	}
	return true;
}
