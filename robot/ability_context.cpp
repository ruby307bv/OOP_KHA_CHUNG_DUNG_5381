#include "ability_context.h"

#include <stdexcept>

#include "game_field.h"
#include "robot.h"

AbilityContext::AbilityContext(Robot& user, GameField& field,
		MovementSystem& movement_system, std::optional<Position> target)
		: user_(user),
			field_(field),
			movement_system_(movement_system),
			target_(target) {
}

Robot& AbilityContext::user() const {
	return user_;
}

GameField& AbilityContext::field() const {
	return field_;
}

MovementSystem& AbilityContext::movement_system() const {
	return movement_system_;
}

const std::optional<Position>& AbilityContext::target() const {
	return target_;
}

Position AbilityContext::UserPosition() const {
	const std::optional<Position> position = field_.FindRobot(user_);
	if (!position.has_value()) {
		throw std::logic_error("Ability user is not on the field");
	}
	return *position;
}

std::optional<AbilityResult> AbilityContext::FindTargetError(
		int max_distance) const {
	if (!target_.has_value()) {
		return AbilityResult::kMissingTarget;
	}
	if (!field_.Contains(target_->column(), target_->row())) {
		return AbilityResult::kInvalidTarget;
	}
	if (UserPosition().DistanceTo(*target_) > max_distance) {
		return AbilityResult::kOutOfRange;
	}
	return std::nullopt;
}
