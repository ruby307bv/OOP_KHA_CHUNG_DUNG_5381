#include "ability_set.h"

#include <stdexcept>
#include <utility>

int AbilitySet::size() const {
	return abilities_.size();
}

bool AbilitySet::IsEmpty() const {
	return abilities_.IsEmpty();
}

bool AbilitySet::Has(AbilityKind kind) const {
	for (int index = 0; index < abilities_.size(); ++index) {
		if (abilities_.At(index).Kind() == kind) {
			return true;
		}
	}
	return false;
}

const Ability& AbilitySet::At(int index) const {
	return abilities_.At(index);
}

void AbilitySet::Add(std::unique_ptr<Ability> ability) {
	if (ability == nullptr) {
		throw std::invalid_argument("Ability must not be null");
	}
	if (Has(ability->Kind())) {
		throw std::logic_error("Robot already has this ability");
	}
	abilities_.Add(std::move(ability));
	upgrade_levels_.push_back(0);
}

void AbilitySet::Upgrade(int index) {
	abilities_.At(index).Upgrade();
	++upgrade_levels_[index];
}

int AbilitySet::UpgradeLevel(int index) const {
	abilities_.At(index);
	return upgrade_levels_[index];
}
