#include "visibility_system.h"

#include <stdexcept>

#include "cell.h"
#include "game_field.h"
#include "robot.h"

VisibilitySystem::VisibilitySystem(const GameField& field,
		const Robot& observer)
		: field_(field),
			observer_(observer),
			discovered_(field.width() * field.height(), false) {
}

void VisibilitySystem::Update() {
	observer_position_ = std::nullopt;
	if (observer_.IsAlive()) {
		observer_position_ = field_.FindRobot(observer_);
	}
	for (int row = 0; row < field_.height(); ++row) {
		for (int column = 0; column < field_.width(); ++column) {
			if (IsVisible(column, row)) {
				discovered_[IndexOf(column, row)] = true;
			}
		}
	}
}

bool VisibilitySystem::IsVisible(int column, int row) const {
	if (!observer_position_.has_value()) {
		return false;
	}
	return observer_position_->DistanceTo(Position(column, row)) <=
			observer_.vision_range();
}

bool VisibilitySystem::IsRemembered(int column, int row) const {
	if (!discovered_[IndexOf(column, row)]) {
		return false;
	}
	const Cell& cell = field_.CellAt(column, row);
	return !cell.IsPassable() || cell.IsSlow() || cell.HasFactory() ||
			cell.HasStatuses();
}

int VisibilitySystem::IndexOf(int column, int row) const {
	if (!field_.Contains(column, row)) {
		throw std::out_of_range("Coordinates are outside the field");
	}
	return row * field_.width() + column;
}

bool VisibilitySystem::IsDiscovered(int column, int row) const {
	return discovered_[IndexOf(column, row)];
}

void VisibilitySystem::MarkDiscovered(int column, int row) {
	discovered_[IndexOf(column, row)] = true;
}
