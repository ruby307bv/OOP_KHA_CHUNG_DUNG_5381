#ifndef ROBOT_LAB_AREA_STRIKE_ABILITY_H_
#define ROBOT_LAB_AREA_STRIKE_ABILITY_H_

#include <vector>

#include "ability.h"

class Robot;

class AreaStrikeAbility : public Ability {
public:
	AreaStrikeAbility();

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
	static constexpr int kInitialRadius = 1;
	static constexpr int kRadiusPerUpgrade = 1;

	std::vector<Robot*> FindVictims(const AbilityContext& context) const;

	int radius_;
};

#endif
