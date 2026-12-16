#include "movement_system.h"

#include <optional>
#include <stdexcept>

#include "random_generator.h"
#include "robot.h"
#include "status_list.h"

MovementSystem::MovementSystem(GameField& field, RandomGenerator& random)
		: field_(field), random_(random) {
}

MoveResult MovementSystem::Move(Robot& robot, Direction direction) {
	const Position source = PositionOf(robot);
	if (direction == Direction::kNone) {
		return MoveResult::kStayed;
	}
	if (robot.IsSlowed()) {
		return MoveResult::kSlowed;
	}
	if (!robot.CanMove()) {
		return MoveResult::kNoMovementLeft;
	}
	const Position target = source.Shifted(direction);
	if (!field_.Contains(target.column(), target.row())) {
		return MoveResult::kBlocked;
	}
	const Cell& target_cell = field_.CellAt(target.column(), target.row());
	if (!target_cell.IsPassable()) {
		return MoveResult::kBlocked;
	}
	if (target_cell.IsOccupied()) {
		Robot& other = *target_cell.occupant();
		robot.InteractWith(other);
		robot.StopMovement();

		if (!other.IsAlive()) {
			field_.RemoveRobot(target.column(), target.row());
		}
		return MoveResult::kInteracted;
	}
	const int cost = target_cell.traversal_difficulty();
	EnterCell(robot, source, target);
	robot.SpendMovement(cost);
	return MoveResult::kMoved;
}

MoveResult MovementSystem::Relocate(Robot& robot, Position target) {
	const Position source = PositionOf(robot);
	if (!field_.Contains(target.column(), target.row()) ||
			!field_.CellAt(target.column(), target.row()).IsFree()) {
		return MoveResult::kBlocked;
	}
	EnterCell(robot, source, target);
	return MoveResult::kMoved;
}

Position MovementSystem::PositionOf(const Robot& robot) const {
	const std::optional<Position> position = field_.FindRobot(robot);
	if (!position.has_value()) {
		throw std::logic_error("Robot is not on the field");
	}
	return *position;
}

void MovementSystem::EnterCell(Robot& robot, const Position& from,
		const Position& to) {
	field_.MoveRobot(from.column(), from.row(), to.column(), to.row());
	const StatusList& cell_statuses = field_.CellAt(to.column(), to.row()).statuses();
	if (cell_statuses.IsEmpty()) {
		return;
	}
	for (int index = 0; index < cell_statuses.size(); ++index) {
		robot.ApplyStatus(cell_statuses.At(index));
	}
	field_.RemoveCellStatus(to.column(), to.row(),
			random_.NextInt(0, cell_statuses.size() - 1));
}
