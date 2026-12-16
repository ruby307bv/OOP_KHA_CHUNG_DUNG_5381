#include "result_messages.h"

std::string ResultMessages::Describe(MoveResult result) const {
	switch (result) {
		case MoveResult::kBlocked:
			return "The way is blocked.";
		case MoveResult::kSlowed:
			return "The robot is slowed and cannot walk this turn.";
		case MoveResult::kNoMovementLeft:
			return "No moves left this turn.";
		case MoveResult::kMoved:
		case MoveResult::kStayed:
		case MoveResult::kInteracted:
			return "";
	}
	return "";
}

std::string ResultMessages::Describe(AbilityResult result) const {
	switch (result) {
		case AbilityResult::kUsed:
			return "Ability used.";
		case AbilityResult::kUnknownAbility:
			return "There is no such ability.";
		case AbilityResult::kOverloaded:
			return "Overload! The ability did not activate, overload is gone.";
		case AbilityResult::kNotEnoughEnergy:
			return "Not enough energy.";
		case AbilityResult::kMissingTarget:
			return "This ability needs a target cell.";
		case AbilityResult::kOutOfRange:
			return "The target is out of range.";
		case AbilityResult::kInvalidTarget:
			return "Invalid target.";
		case AbilityResult::kNoTargets:
			return "There are no robots in range.";
		case AbilityResult::kUserDestroyed:
			return "The robot is destroyed.";
		case AbilityResult::kTurnLimitReached:
			return "Only one ability can be used per turn on this difficulty.";
	}
	return "";
}

std::string ResultMessages::Describe(GameState state) const {
	switch (state) {
		case GameState::kVictory:
			return "All enemy robots are destroyed. Level passed!";
		case GameState::kDefeat:
			return "Your robot is destroyed. Game over.";
		case GameState::kOutOfTurns:
			return "No turns left and enemies remain. Game over.";
		case GameState::kAllyDestroyed:
			return "An allied robot is destroyed. Game over.";
		case GameState::kInProgress:
			break;
	}
	return "";
}

std::string ResultMessages::DescribeItem(bool used) const {
	return used ? "Item used." : "There is no such item.";
}

std::string ResultMessages::DescribeInvalidChoice() const {
	return "Invalid choice.";
}

std::string ResultMessages::DescribeTargetRequest(int ability_index) const {
	return "Ability " + std::to_string(ability_index + 1) +
			" selected: click a target cell on a map (cancel key or right click cancels).";
}

std::string ResultMessages::DescribeAutomaticTurnEnd() const {
	return "Nothing left to do this turn, the turn ended automatically.";
}
