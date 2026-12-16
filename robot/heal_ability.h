#ifndef ROBOT_LAB_HEAL_ABILITY_H_
#define ROBOT_LAB_HEAL_ABILITY_H_

#include "ability.h"

class HealAbility : public Ability {
public:
	HealAbility();

	AbilityKind Kind() const override;
	std::string Describe() const override;
	int EnergyCost() const override;
	int Range() const override;
	bool NeedsTarget() const override;
	AbilityResult Use(AbilityContext& context) const override;
	void Upgrade() override;
	std::unique_ptr<Ability> Clone() const override;

private:
	static constexpr int kEnergyCost = 15;
	static constexpr int kInitialAmount = 30;
	static constexpr int kAmountPerUpgrade = 15;

	int amount_;
};

#endif
