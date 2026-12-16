#include "ability_catalog.h"

#include <stdexcept>

#include "ability_set.h"
#include "area_strike_ability.h"
#include "heal_ability.h"
#include "ranged_strike_ability.h"
#include "teleport_ability.h"

std::vector<AbilityKind> AbilityCatalog::AllKinds() const {
	return {AbilityKind::kAreaStrike, AbilityKind::kRangedStrike,
			AbilityKind::kHeal, AbilityKind::kTeleport};
}

std::vector<AbilityKind> AbilityCatalog::MissingFrom(
		const AbilitySet& owned) const {
	std::vector<AbilityKind> missing;
	for (AbilityKind kind : AllKinds()) {
		if (!owned.Has(kind)) {
			missing.push_back(kind);
		}
	}
	return missing;
}

std::unique_ptr<Ability> AbilityCatalog::Create(AbilityKind kind) const {
	switch (kind) {
		case AbilityKind::kAreaStrike:
			return std::make_unique<AreaStrikeAbility>();
		case AbilityKind::kRangedStrike:
			return std::make_unique<RangedStrikeAbility>();
		case AbilityKind::kHeal:
			return std::make_unique<HealAbility>();
		case AbilityKind::kTeleport:
			return std::make_unique<TeleportAbility>();
	}
	throw std::invalid_argument("Unknown ability kind");
}
