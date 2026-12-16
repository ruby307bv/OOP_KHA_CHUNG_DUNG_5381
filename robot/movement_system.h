#ifndef ROBOT_LAB_MOVEMENT_SYSTEM_H_
#define ROBOT_LAB_MOVEMENT_SYSTEM_H_

#include "direction.h"
#include "game_field.h"
#include "move_result.h"
#include "position.h"

class RandomGenerator;
class Robot;

class MovementSystem {
public:
	MovementSystem(GameField& field, RandomGenerator& random);

	MoveResult Move(Robot& robot, Direction direction);

	MoveResult Relocate(Robot& robot, Position target);

private:
	Position PositionOf(const Robot& robot) const;

	void EnterCell(Robot& robot, const Position& from, const Position& to);

	GameField& field_;
	RandomGenerator& random_;
};

#endif
