#include "area_strike_ability.h"

#include <string>

#include "ability_context.h"
#include "cell.h"
#include "game_field.h"
#include "overload_status.h"
#include "position.h"
#include "robot.h"

AreaStrikeAbility::AreaStrikeAbility() : radius_(kInitialRadius) {
}

AbilityKind AreaStrikeAbility::Kind() const {
	return AbilityKind::kAreaStrike;
}

std::string AreaStrikeAbility::Describe() const {
	return "Area strike (radius " + std::to_string(radius_) + ", " +
			std::to_string(kEnergyCost) + " EN)";
}

int AreaStrikeAbility::EnergyCost() const {
	return kEnergyCost;
}

int AreaStrikeAbility::Range() const {
	return radius_;
}

bool AreaStrikeAbility::NeedsTarget() const {
	return false;
}

AbilityResult AreaStrikeAbility::Use(AbilityContext& context) const {
	Robot& user = context.user();
	const std::vector<Robot*> victims = FindVictims(context);
	if (victims.empty()) {
		return AbilityResult::kNoTargets;
	}
	const int damage = user.attack_power();
	for (Robot* victim : victims) {
		user.GainExperience(victim->TakeDamage(damage));
		victim->ApplyStatus(OverloadStatus());
	}
	return AbilityResult::kUsed;
}

void AreaStrikeAbility::Upgrade() {
	radius_ += kRadiusPerUpgrade;
}

std::unique_ptr<Ability> AreaStrikeAbility::Clone() const {
	return std::make_unique<AreaStrikeAbility>(*this);
}

std::vector<Robot*> AreaStrikeAbility::FindVictims(
		const AbilityContext& context) const {
	const GameField& field = context.field();
	const Position center = context.UserPosition();
	std::vector<Robot*> victims;
	for (int row = center.row() - radius_; row <= center.row() + radius_; ++row) {
		for (int column = center.column() - radius_;
				column <= center.column() + radius_; ++column) {
			if (!field.Contains(column, row)) {
				continue;
			}
			Robot* occupant = field.CellAt(column, row).occupant();
			if (occupant != nullptr && occupant != &context.user() &&
					occupant->IsAlive()) {
				victims.push_back(occupant);
			}
		}
	}
	return victims;
}
