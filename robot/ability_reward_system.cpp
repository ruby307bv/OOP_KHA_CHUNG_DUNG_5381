#include "ability_reward_system.h"

#include "ability.h"
#include "ability_catalog.h"
#include "ability_set.h"
#include "robot.h"

AbilityRewardSystem::AbilityRewardSystem(const AbilityCatalog& catalog,
		bool allow_upgrades)
		: catalog_(catalog), allow_upgrades_(allow_upgrades) {
}

bool AbilityRewardSystem::HasPendingChoice(const Robot& player) const {
	return NeedsStartingAbility(player) || !ChoiceOptions(player).empty();
}

std::string AbilityRewardSystem::ChoiceTitle(const Robot& player) const {
	if (NeedsStartingAbility(player)) {
		return "Choose your starting ability:";
	}
	return "Rank " + std::to_string(player.rank()) + "! Choose a reward:";
}

std::vector<std::string> AbilityRewardSystem::ChoiceOptions(
		const Robot& player) const {
	if (NeedsStartingAbility(player)) {
		return DescribeKinds(catalog_.AllKinds(), "");
	}
	if (player.pending_rank_rewards() <= 0) {
		return {};
	}
	std::vector<std::string> options =
			DescribeKinds(catalog_.MissingFrom(player.abilities()), "Learn ");
	if (!allow_upgrades_) {
		return options;
	}
	for (int index = 0; index < player.abilities().size(); ++index) {
		options.push_back("Upgrade " + player.abilities().At(index).Describe());
	}
	return options;
}

bool AbilityRewardSystem::ApplyChoice(Robot& player, int index) const {
	const int option_count = static_cast<int>(ChoiceOptions(player).size());
	if (index < 0 || index >= option_count) {
		return false;
	}
	if (NeedsStartingAbility(player)) {
		player.LearnAbility(catalog_.Create(catalog_.AllKinds()[index]));
		return true;
	}
	const std::vector<AbilityKind> missing =
			catalog_.MissingFrom(player.abilities());
	const int missing_count = static_cast<int>(missing.size());
	if (index < missing_count) {
		player.LearnAbility(catalog_.Create(missing[index]));
	} else {
		player.UpgradeAbility(index - missing_count);
	}
	player.ClaimRankReward();
	return true;
}

bool AbilityRewardSystem::NeedsStartingAbility(const Robot& player) const {
	return player.abilities().IsEmpty();
}

std::vector<std::string> AbilityRewardSystem::DescribeKinds(
		const std::vector<AbilityKind>& kinds, const std::string& prefix) const {
	std::vector<std::string> descriptions;
	for (AbilityKind kind : kinds) {
		descriptions.push_back(prefix + catalog_.Create(kind)->Describe());
	}
	return descriptions;
}
