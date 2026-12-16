#include "player_command.h"

#include <stdexcept>

PlayerCommand::PlayerCommand(PlayerCommandType type, Direction direction,
		int index, std::optional<Position> target)
		: type_(type), direction_(direction), index_(index), target_(target) {
	if (type == PlayerCommandType::kMove && direction == Direction::kNone) {
		throw std::invalid_argument("Move command needs a direction");
	}
	if (type == PlayerCommandType::kTargetCell && !target.has_value()) {
		throw std::invalid_argument("Target command needs a cell");
	}
	if (index < 0) {
		throw std::invalid_argument("Command index must not be negative");
	}
}

PlayerCommandType PlayerCommand::type() const {
	return type_;
}

Direction PlayerCommand::direction() const {
	return direction_;
}

int PlayerCommand::index() const {
	return index_;
}

const std::optional<Position>& PlayerCommand::target() const {
	return target_;
}
