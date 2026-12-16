#include "robot_factory.h"

#include <stdexcept>

#include "cell.h"
#include "game_field.h"

RobotFactory::RobotFactory(Position top_left, int spawn_interval,
		const Robot& blueprint)
		: top_left_(top_left),
			spawn_interval_(spawn_interval),
			turns_since_spawn_(0),
			blueprint_(blueprint) {
	if (spawn_interval <= 0) {
		throw std::invalid_argument("Spawn interval must be positive");
	}
}

const Position& RobotFactory::top_left() const {
	return top_left_;
}

int RobotFactory::spawn_interval() const {
	return spawn_interval_;
}

const Robot& RobotFactory::blueprint() const {
	return blueprint_;
}

bool RobotFactory::Covers(int column, int row) const {
	return column >= top_left_.column() && column < top_left_.column() + kSize &&
			row >= top_left_.row() && row < top_left_.row() + kSize;
}

void RobotFactory::AdvanceTurn() {
	if (turns_since_spawn_ < spawn_interval_) {
		++turns_since_spawn_;
	}
}

bool RobotFactory::IsReady() const {
	return turns_since_spawn_ == spawn_interval_;
}

std::optional<Position> RobotFactory::FindSpawnPosition(
		const GameField& field) const {
	for (int row = top_left_.row() - 1; row <= top_left_.row() + kSize; ++row) {
		for (int column = top_left_.column() - 1;
				column <= top_left_.column() + kSize; ++column) {
			if (!Covers(column, row) && field.Contains(column, row) &&
					field.CellAt(column, row).IsFree()) {
				return Position(column, row);
			}
		}
	}
	return std::nullopt;
}

Robot RobotFactory::Produce() {
	if (!IsReady()) {
		throw std::logic_error("Factory is not ready yet");
	}
	turns_since_spawn_ = 0;
	return blueprint_;
}

int RobotFactory::turns_since_spawn() const {
	return turns_since_spawn_;
}

void RobotFactory::RestoreProgress(int turns_since_spawn) {
	if (turns_since_spawn < 0 || turns_since_spawn > spawn_interval_) {
		throw std::invalid_argument("Saved factory progress is invalid");
	}
	turns_since_spawn_ = turns_since_spawn;
}
