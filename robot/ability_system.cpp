#include "ability_system.h"

#include "ability.h"
#include "ability_context.h"
#include "robot.h"

AbilitySystem::AbilitySystem(GameField& field, MovementSystem& movement_system)
		: field_(field), movement_system_(movement_system) {
}

AbilityResult AbilitySystem::Use(Robot& user, int ability_index,
		std::optional<Position> target) {
	if (!user.IsAlive()) {
		return AbilityResult::kUserDestroyed;
	}
	if (ability_index < 0 || ability_index >= user.abilities().size()) {
		return AbilityResult::kUnknownAbility;
	}
	if (user.ConsumeAbilityBlock()) {
		return AbilityResult::kOverloaded;
	}
	const Ability& ability = user.abilities().At(ability_index);
	const int cost = ability.EnergyCost();
	if (user.energy().current() < cost) {
		return AbilityResult::kNotEnoughEnergy;
	}
	AbilityContext context(user, field_, movement_system_, target);
	const AbilityResult result = ability.Use(context);
	if (result == AbilityResult::kUsed) {
		user.SpendEnergy(cost);
	}
	return result;
}
