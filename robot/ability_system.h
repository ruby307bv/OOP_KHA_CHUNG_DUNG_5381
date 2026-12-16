#ifndef ROBOT_LAB_ABILITY_SYSTEM_H_
#define ROBOT_LAB_ABILITY_SYSTEM_H_

#include <optional>

#include "ability_result.h"
#include "position.h"

class GameField;
class MovementSystem;
class Robot;

class AbilitySystem {
public:
	AbilitySystem(GameField& field, MovementSystem& movement_system);

	AbilityResult Use(Robot& user, int ability_index,
			std::optional<Position> target);

private:
	GameField& field_;
	MovementSystem& movement_system_;
};

#endif
