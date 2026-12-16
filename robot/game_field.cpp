#include "game_field.h"

#include <stdexcept>

#include "robot_factory.h"
#include "status.h"

GameField::GameField(int width, int height) : width_(width), height_(height) {
	ValidateSize(width);
	ValidateSize(height);
	cells_.resize(width_ * height_);
}

int GameField::width() const {
	return width_;
}

int GameField::height() const {
	return height_;
}

bool GameField::Contains(int column, int row) const {
	return column >= 0 && column < width_ && row >= 0 && row < height_;
}

const Cell& GameField::CellAt(int column, int row) const {
	return cells_[IndexOf(column, row)];
}

void GameField::SetPassable(int column, int row, bool passable) {
	MutableCellAt(column, row).SetPassable(passable);
}

void GameField::SetTraversalDifficulty(int column, int row, int difficulty) {
	MutableCellAt(column, row).SetTraversalDifficulty(difficulty);
}

void GameField::AddCellStatus(int column, int row, const Status& status) {
	MutableCellAt(column, row).AddStatus(status);
}

void GameField::RemoveCellStatus(int column, int row, int index) {
	MutableCellAt(column, row).RemoveStatus(index);
}

void GameField::PlaceFactory(const RobotFactory& factory) {
	const int left = factory.top_left().column();
	const int top = factory.top_left().row();
	const int right = left + RobotFactory::kSize;
	const int bottom = top + RobotFactory::kSize;
	for (int row = top; row < bottom; ++row) {
		for (int column = left; column < right; ++column) {
			if (!Contains(column, row) || !CellAt(column, row).IsFree()) {
				throw std::logic_error("Factory needs free cells inside the field");
			}
		}
	}
	for (int row = top; row < bottom; ++row) {
		for (int column = left; column < right; ++column) {
			MutableCellAt(column, row).PlaceFactory();
		}
	}
}

void GameField::PlaceRobot(Robot& robot, int column, int row) {
	Cell& cell = MutableCellAt(column, row);
	if (FindRobot(robot).has_value()) {
		throw std::logic_error("Robot is already on the field");
	}
	cell.PlaceRobot(robot);
	robot_positions_.emplace(&robot, Position(column, row));
}

void GameField::RemoveRobot(int column, int row) {
	Cell& cell = MutableCellAt(column, row);
	if (cell.IsOccupied()) {
		robot_positions_.erase(cell.occupant());
	}
	cell.RemoveRobot();
}

void GameField::MoveRobot(int from_column, int from_row, int to_column,
		int to_row) {
	Cell& source = MutableCellAt(from_column, from_row);
	Cell& destination = MutableCellAt(to_column, to_row);
	if (!source.IsOccupied()) {
		throw std::logic_error("There is no robot to move");
	}
	if (&source == &destination) {
		return;
	}

	Robot& robot = *source.occupant();
	destination.PlaceRobot(robot);
	source.RemoveRobot();
	robot_positions_.at(&robot) = Position(to_column, to_row);
}

void GameField::ValidateSize(int size) const {
	if (size < kMinSize || size > kMaxSize) {
		throw std::invalid_argument("Field size is out of allowed range");
	}
}

int GameField::IndexOf(int column, int row) const {
	if (!Contains(column, row)) {
		throw std::out_of_range("Coordinates are outside the field");
	}
	return row * width_ + column;
}

Cell& GameField::MutableCellAt(int column, int row) {
	return cells_[IndexOf(column, row)];
}

std::optional<Position> GameField::FindRobot(const Robot& robot) const {
	const auto found = robot_positions_.find(&robot);
	if (found == robot_positions_.end()) {
		return std::nullopt;
	}
	return found->second;
}
