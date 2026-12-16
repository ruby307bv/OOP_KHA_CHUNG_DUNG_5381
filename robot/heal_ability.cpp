#include "heal_ability.h"

#include <string>

#include "ability_context.h"
#include "robot.h"
#include "shield_status.h"

HealAbility::HealAbility() : amount_(kInitialAmount) {
}

AbilityKind HealAbility::Kind() const {
	return AbilityKind::kHeal;
}

std::string HealAbility::Describe() const {
	return "Heal (+" + std::to_string(amount_) + " HP, " +
			std::to_string(kEnergyCost) + " EN)";
}

int HealAbility::EnergyCost() const {
	return kEnergyCost;
}

int HealAbility::Range() const {
	return 0;
}

bool HealAbility::NeedsTarget() const {
	return false;
}

AbilityResult HealAbility::Use(AbilityContext& context) const {
	Robot& user = context.user();
	const int restored = user.RestoreHealth(amount_);
	const int excess = amount_ - restored;
	if (excess > 0) {
		user.ApplyStatus(ShieldStatus(excess));
	}
	return AbilityResult::kUsed;
}

void HealAbility::Upgrade() {
	amount_ += kAmountPerUpgrade;
}

std::unique_ptr<Ability> HealAbility::Clone() const {
	return std::make_unique<HealAbility>(*this);
}
