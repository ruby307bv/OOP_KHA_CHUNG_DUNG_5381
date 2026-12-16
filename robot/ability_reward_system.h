#ifndef ROBOT_LAB_ABILITY_REWARD_SYSTEM_H_
#define ROBOT_LAB_ABILITY_REWARD_SYSTEM_H_

#include <string>
#include <vector>

#include "ability_kind.h"

class AbilityCatalog;
class Robot;

class AbilityRewardSystem {
public:
	AbilityRewardSystem(const AbilityCatalog& catalog, bool allow_upgrades);

	bool HasPendingChoice(const Robot& player) const;

	std::string ChoiceTitle(const Robot& player) const;

	std::vector<std::string> ChoiceOptions(const Robot& player) const;

	bool ApplyChoice(Robot& player, int index) const;

private:
	bool NeedsStartingAbility(const Robot& player) const;

	std::vector<std::string> DescribeKinds(const std::vector<AbilityKind>& kinds,
			const std::string& prefix) const;

	const AbilityCatalog& catalog_;
	bool allow_upgrades_;
};

#endif
