#ifndef ROBOT_LAB_ABILITY_CATALOG_H_
#define ROBOT_LAB_ABILITY_CATALOG_H_

#include <memory>
#include <vector>

#include "ability.h"
#include "ability_kind.h"

class AbilitySet;

class AbilityCatalog {
public:
	std::vector<AbilityKind> AllKinds() const;

	std::vector<AbilityKind> MissingFrom(const AbilitySet& owned) const;

	std::unique_ptr<Ability> Create(AbilityKind kind) const;
};

#endif
