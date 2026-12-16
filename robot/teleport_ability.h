#ifndef ROBOT_LAB_TELEPORT_ABILITY_H_
#define ROBOT_LAB_TELEPORT_ABILITY_H_

#include "ability.h"

class TeleportAbility : public Ability {
public:
	TeleportAbility();

	AbilityKind Kind() const override;
	std::string Describe() const override;
	int EnergyCost() const override;
	int Range() const override;
	bool NeedsTarget() const override;
	AbilityResult Use(AbilityContext& context) const override;
	void Upgrade() override;
	std::unique_ptr<Ability> Clone() const override;

private:
	static constexpr int kRange = 5;
	static constexpr int kInitialEnergyCost = 30;
	static constexpr int kEnergyCostPerUpgrade = 5;
	static constexpr int kMinEnergyCost = 5;

	int energy_cost_;
};

#endif
