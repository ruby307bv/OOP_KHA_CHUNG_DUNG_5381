#include "ranged_strike_ability.h"

#include <optional>
#include <string>

#include "ability_context.h"
#include "burn_status.h"
#include "cell.h"
#include "game_field.h"
#include "position.h"
#include "robot.h"

RangedStrikeAbility::RangedStrikeAbility() : damage_(kInitialDamage) {
}

AbilityKind RangedStrikeAbility::Kind() const {
	return AbilityKind::kRangedStrike;
}

std::string RangedStrikeAbility::Describe() const {
	return "Ranged strike (damage " + std::to_string(damage_) + ", range " +
			std::to_string(kRange) + ", " + std::to_string(kEnergyCost) + " EN)";
}

int RangedStrikeAbility::EnergyCost() const {
	return kEnergyCost;
}

int RangedStrikeAbility::Range() const {
	return kRange;
}

bool RangedStrikeAbility::NeedsTarget() const {
	return true;
}

AbilityResult RangedStrikeAbility::Use(AbilityContext& context) const {
	const std::optional<AbilityResult> error = context.FindTargetError(kRange);
	if (error.has_value()) {
		return *error;
	}
	const Position target = *context.target();
	Robot* victim = context.field().CellAt(target.column(), target.row()).occupant();
	if (victim == nullptr || victim == &context.user() || !victim->IsAlive()) {
		return AbilityResult::kInvalidTarget;
	}
	context.user().GainExperience(victim->TakeDamage(damage_));
	victim->ApplyStatus(BurnStatus(kBurnTurns, kBurnDamage));
	return AbilityResult::kUsed;
}

void RangedStrikeAbility::Upgrade() {
	damage_ += kDamagePerUpgrade;
}

std::unique_ptr<Ability> RangedStrikeAbility::Clone() const {
	return std::make_unique<RangedStrikeAbility>(*this);
}
