#ifndef ROBOT_LAB_ABILITY_SET_H_
#define ROBOT_LAB_ABILITY_SET_H_

#include <memory>
#include <vector>

#include "ability.h"
#include "ability_kind.h"
#include "polymorphic_vector.h"

class AbilitySet {
public:
	int size() const;
	bool IsEmpty() const;
	bool Has(AbilityKind kind) const;

	const Ability& At(int index) const;

	int UpgradeLevel(int index) const;

	void Add(std::unique_ptr<Ability> ability);

	void Upgrade(int index);

private:
	PolymorphicVector<Ability> abilities_;
	std::vector<int> upgrade_levels_;
};

#endif
