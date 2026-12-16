#ifndef ROBOT_LAB_ENEMY_CONTROLLER_H_
#define ROBOT_LAB_ENEMY_CONTROLLER_H_

#include <optional>
#include <vector>

#include "direction.h"
#include "game_field.h"
#include "movement_system.h"
#include "position.h"

class AbilitySystem;
class Robot;

class EnemyController {
public:
	using Targets = std::vector<const Robot*>;

	EnemyController(const GameField& field, MovementSystem& movement_system,
			AbilitySystem& ability_system);

	void TakeTurn(Robot& enemy, const Targets& targets);

	void TakeStep(Robot& enemy, const Targets& targets);

private:
	const Robot* NearestTarget(const Robot& enemy, const Targets& targets) const;

	void UseAbilities(Robot& enemy, const Targets& targets);

	void HealWhileDamaged(Robot& enemy, int ability_index);

	void TeleportTowards(Robot& enemy, int ability_index, const Robot& target);

	std::optional<Position> FindTeleportCell(const Position& from,
			const Position& goal, int range) const;

	void MoveTowards(Robot& enemy, const Targets& targets);

	bool StepTowards(Robot& enemy, const Targets& targets);

	Direction StepAlong(int delta, Direction toward_negative,
			Direction toward_positive) const;

	const GameField& field_;
	MovementSystem& movement_system_;
	AbilitySystem& ability_system_;
};

#endif
