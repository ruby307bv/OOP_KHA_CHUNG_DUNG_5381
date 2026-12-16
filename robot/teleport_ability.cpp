#include "teleport_ability.h"

#include <algorithm>
#include <optional>
#include <string>

#include "ability_context.h"
#include "cell.h"
#include "game_field.h"
#include "move_result.h"
#include "movement_system.h"
#include "position.h"

TeleportAbility::TeleportAbility() : energy_cost_(kInitialEnergyCost) {
}

AbilityKind TeleportAbility::Kind() const {
	return AbilityKind::kTeleport;
}

std::string TeleportAbility::Describe() const {
	return "Teleport (range " + std::to_string(kRange) + ", " +
			std::to_string(energy_cost_) + " EN)";
}

int TeleportAbility::EnergyCost() const {
	return energy_cost_;
}

int TeleportAbility::Range() const {
	return kRange;
}

bool TeleportAbility::NeedsTarget() const {
	return true;
}

AbilityResult TeleportAbility::Use(AbilityContext& context) const {
	const std::optional<AbilityResult> error = context.FindTargetError(kRange);
	if (error.has_value()) {
		return *error;
	}
	const Position target = *context.target();
	if (!context.field().CellAt(target.column(), target.row()).IsFree()) {
		return AbilityResult::kInvalidTarget;
	}
	const MoveResult result =
			context.movement_system().Relocate(context.user(), target);
	if (result != MoveResult::kMoved) {
		return AbilityResult::kInvalidTarget;
	}
	return AbilityResult::kUsed;
}

void TeleportAbility::Upgrade() {
	energy_cost_ = std::max(kMinEnergyCost, energy_cost_ - kEnergyCostPerUpgrade);
}

std::unique_ptr<Ability> TeleportAbility::Clone() const {
	return std::make_unique<TeleportAbility>(*this);
}
