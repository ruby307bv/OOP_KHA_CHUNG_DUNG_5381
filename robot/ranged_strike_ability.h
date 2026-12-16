#ifndef ROBOT_LAB_RANGED_STRIKE_ABILITY_H_
#define ROBOT_LAB_RANGED_STRIKE_ABILITY_H_

#include "ability.h"

class RangedStrikeAbility : public Ability {
public:
	RangedStrikeAbility();

	AbilityKind Kind() const override;
	std::string Describe() const override;
	int EnergyCost() const override;
	int Range() const override;
	bool NeedsTarget() const override;
	AbilityResult Use(AbilityContext& context) const override;
	void Upgrade() override;
	std::unique_ptr<Ability> Clone() const override;

private:
	static constexpr int kEnergyCost = 20;
	static constexpr int kRange = 3;
	static constexpr int kInitialDamage = 15;
	static constexpr int kDamagePerUpgrade = 10;
	static constexpr int kBurnTurns = 3;
	static constexpr int kBurnDamage = 5;

	int damage_;
};

#endif
