#include "cell.h"

#include <stdexcept>

#include "status.h"

Cell::Cell()
		: passable_(true),
			has_factory_(false),
			traversal_difficulty_(kMinTraversalDifficulty),
			occupant_(nullptr) {
}

bool Cell::IsPassable() const {
	return passable_ && !has_factory_;
}

bool Cell::IsOccupied() const {
	return occupant_ != nullptr;
}

bool Cell::IsFree() const {
	return IsPassable() && !IsOccupied();
}

bool Cell::HasFactory() const {
	return has_factory_;
}

bool Cell::IsSlow() const {
	return IsPassable() && traversal_difficulty_ > kMinTraversalDifficulty;
}

int Cell::traversal_difficulty() const {
	return traversal_difficulty_;
}

Robot* Cell::occupant() const {
	return occupant_;
}

bool Cell::HasStatuses() const {
	return !statuses_.IsEmpty();
}

const StatusList& Cell::statuses() const {
	return statuses_;
}

void Cell::SetPassable(bool passable) {
	if (!passable && IsOccupied()) {
		throw std::logic_error("Occupied cell cannot become impassable");
	}
	passable_ = passable;
	if (!passable) {
		statuses_ = StatusList();
	}
}

void Cell::SetTraversalDifficulty(int difficulty) {
	if (difficulty < kMinTraversalDifficulty ||
			difficulty > kMaxTraversalDifficulty) {
		throw std::invalid_argument("Traversal difficulty is out of range");
	}
	traversal_difficulty_ = difficulty;
}

void Cell::PlaceFactory() {
	if (!IsFree()) {
		throw std::logic_error("Factory needs a free passable cell");
	}
	has_factory_ = true;
	statuses_ = StatusList();
}

void Cell::PlaceRobot(Robot& robot) {
	if (!IsPassable()) {
		throw std::logic_error("Robot cannot stand on an impassable cell");
	}
	if (IsOccupied()) {
		throw std::logic_error("Cell is already occupied");
	}
	occupant_ = &robot;
}

void Cell::RemoveRobot() {
	occupant_ = nullptr;
}

void Cell::AddStatus(const Status& status) {
	if (!IsPassable()) {
		throw std::logic_error("Only a passable cell can carry statuses");
	}
	statuses_.Add(status.Clone());
}

void Cell::RemoveStatus(int index) {
	statuses_.RemoveAt(index);
}
