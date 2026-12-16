#ifndef ROBOT_LAB_ABILITY_CONTEXT_H_
#define ROBOT_LAB_ABILITY_CONTEXT_H_

#include <optional>

#include "ability_result.h"
#include "position.h"

class GameField;
class MovementSystem;
class Robot;

class AbilityContext {
public:
	AbilityContext(Robot& user, GameField& field, MovementSystem& movement_system,
			std::optional<Position> target);

	Robot& user() const;
	GameField& field() const;
	MovementSystem& movement_system() const;
	const std::optional<Position>& target() const;

	Position UserPosition() const;

	std::optional<AbilityResult> FindTargetError(int max_distance) const;

private:
	Robot& user_;
	GameField& field_;
	MovementSystem& movement_system_;
	std::optional<Position> target_;
};

#endif
