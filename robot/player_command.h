#ifndef ROBOT_LAB_PLAYER_COMMAND_H_
#define ROBOT_LAB_PLAYER_COMMAND_H_

#include <optional>

#include "direction.h"
#include "player_command_type.h"
#include "position.h"

class PlayerCommand {
public:
	explicit PlayerCommand(PlayerCommandType type,
			Direction direction = Direction::kNone, int index = 0,
			std::optional<Position> target = std::nullopt);

	PlayerCommandType type() const;
	Direction direction() const;
	int index() const;
	const std::optional<Position>& target() const;

private:
	PlayerCommandType type_;
	Direction direction_;
	int index_;
	std::optional<Position> target_;
};

#endif
