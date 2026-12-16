#include "enemy_controller.h"

#include <cstdlib>

#include "ability.h"
#include "ability_set.h"
#include "ability_system.h"
#include "robot.h"

EnemyController::EnemyController(const GameField& field,
		MovementSystem& movement_system, AbilitySystem& ability_system)
		: field_(field),
			movement_system_(movement_system),
			ability_system_(ability_system) {
}

void EnemyController::TakeTurn(Robot& enemy, const Targets& targets) {
	UseAbilities(enemy, targets);
	MoveTowards(enemy, targets);
}

void EnemyController::TakeStep(Robot& enemy, const Targets& targets) {
	if (enemy.CanMove()) {
		StepTowards(enemy, targets);
	}
}

const Robot* EnemyController::NearestTarget(const Robot& enemy,
		const Targets& targets) const {
	const std::optional<Position> from = field_.FindRobot(enemy);
	if (!from.has_value()) {
		return nullptr;
	}
	const Robot* nearest = nullptr;
	int nearest_distance = 0;
	for (const Robot* target : targets) {
		const std::optional<Position> position = field_.FindRobot(*target);
		if (!target->IsAlive() || !position.has_value()) {
			continue;
		}
		const int distance = from->DistanceTo(*position);
		if (nearest == nullptr || distance < nearest_distance) {
			nearest = target;
			nearest_distance = distance;
		}
	}
	return nearest;
}

void EnemyController::UseAbilities(Robot& enemy, const Targets& targets) {
	for (int index = 0; index < enemy.abilities().size(); ++index) {
		switch (enemy.abilities().At(index).Kind()) {
			case AbilityKind::kHeal:
				HealWhileDamaged(enemy, index);
				break;
			case AbilityKind::kTeleport: {
				const Robot* target = NearestTarget(enemy, targets);
				if (target != nullptr) {
					TeleportTowards(enemy, index, *target);
				}
				break;
			}
			case AbilityKind::kAreaStrike:
			case AbilityKind::kRangedStrike:
				break;
		}
	}
}

void EnemyController::HealWhileDamaged(Robot& enemy, int ability_index) {
	while (enemy.IsAlive() && !enemy.health().IsFull()) {
		if (ability_system_.Use(enemy, ability_index, std::nullopt) !=
				AbilityResult::kUsed) {
			return;
		}
	}
}

void EnemyController::TeleportTowards(Robot& enemy, int ability_index,
		const Robot& target) {
	const std::optional<Position> from = field_.FindRobot(enemy);
	const std::optional<Position> goal = field_.FindRobot(target);
	if (!from.has_value() || !goal.has_value()) {
		return;
	}
	const int current_distance = from->DistanceTo(*goal);
	if (current_distance <= 1) {
		return;
	}
	const std::optional<Position> destination = FindTeleportCell(*from, *goal,
			enemy.abilities().At(ability_index).Range());
	if (destination.has_value() &&
			destination->DistanceTo(*goal) < current_distance) {
		ability_system_.Use(enemy, ability_index, destination);
	}
}

std::optional<Position> EnemyController::FindTeleportCell(const Position& from,
		const Position& goal, int range) const {
	std::optional<Position> best;
	for (int row = from.row() - range; row <= from.row() + range; ++row) {
		for (int column = from.column() - range; column <= from.column() + range;
				++column) {
			if (!field_.Contains(column, row) ||
					!field_.CellAt(column, row).IsFree()) {
				continue;
			}
			const Position candidate(column, row);
			if (!best.has_value() ||
					candidate.DistanceTo(goal) < best->DistanceTo(goal)) {
				best = candidate;
			}
		}
	}
	return best;
}

void EnemyController::MoveTowards(Robot& enemy, const Targets& targets) {
	while (enemy.CanMove()) {
		if (!StepTowards(enemy, targets)) {
			return;
		}
	}
}

bool EnemyController::StepTowards(Robot& enemy, const Targets& targets) {
	const Robot* target = NearestTarget(enemy, targets);
	if (target == nullptr) {
		return false;
	}
	const std::optional<Position> from = field_.FindRobot(enemy);
	const std::optional<Position> to = field_.FindRobot(*target);
	if (!from.has_value() || !to.has_value()) {
		return false;
	}
	const int column_delta = to->column() - from->column();
	const int row_delta = to->row() - from->row();
	const Direction horizontal =
			StepAlong(column_delta, Direction::kLeft, Direction::kRight);
	const Direction vertical =
			StepAlong(row_delta, Direction::kUp, Direction::kDown);

	const bool horizontal_first = std::abs(column_delta) >= std::abs(row_delta);
	const Direction primary = horizontal_first ? horizontal : vertical;
	const Direction secondary = horizontal_first ? vertical : horizontal;
	MoveResult result = movement_system_.Move(enemy, primary);
	if (result == MoveResult::kBlocked) {
		result = movement_system_.Move(enemy, secondary);
	}
	return result == MoveResult::kMoved;
}

Direction EnemyController::StepAlong(int delta, Direction toward_negative,
		Direction toward_positive) const {
	if (delta < 0) {
		return toward_negative;
	}
	if (delta > 0) {
		return toward_positive;
	}
	return Direction::kNone;
}
