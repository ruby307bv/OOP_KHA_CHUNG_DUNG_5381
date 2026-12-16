#include "player_action_controller.h"

#include "ability.h"
#include "ability_set.h"
#include "level.h"
#include "game_state.h"
#include "robot.h"

PlayerActionController::PlayerActionController(Level& game)
		: game_(game), selected_ability_(std::nullopt) {
}

void PlayerActionController::Handle(const PlayerCommand& command) {
	if (game_.HasPendingChoice()) {
		HandleChoice(command);
		return;
	}
	if (game_.state() == GameState::kInProgress) {
		HandleTurnCommand(command);
	}
}

const std::string& PlayerActionController::message() const {
	return message_;
}

std::optional<int> PlayerActionController::selected_ability() const {
	return selected_ability_;
}

void PlayerActionController::HandleChoice(const PlayerCommand& command) {
	if (command.type() != PlayerCommandType::kSelectSlot) {
		return;
	}
	if (!game_.ChooseOption(command.index())) {
		message_ = messages_.DescribeInvalidChoice();
		return;
	}
	message_.clear();
	EndTurnIfNothingLeft();
}

void PlayerActionController::HandleTurnCommand(const PlayerCommand& command) {
	const PlayerCommandType type = command.type();
	if (type == PlayerCommandType::kTargetCell) {
		if (selected_ability_.has_value()) {
			UseAbility(*selected_ability_, command.target());
		}
		return;
	}

	selected_ability_.reset();
	switch (type) {
		case PlayerCommandType::kMove:
			message_ = messages_.Describe(game_.MovePlayer(command.direction()));
			EndTurnIfNothingLeft();
			break;
		case PlayerCommandType::kSelectSlot:
			SelectAbility(command.index());
			break;
		case PlayerCommandType::kUseItem:
			message_ = messages_.DescribeItem(game_.UsePlayerItem(command.index()));
			EndTurnIfNothingLeft();
			break;
		case PlayerCommandType::kEndTurn:
			message_.clear();
			game_.EndPlayerTurn();
			break;
		case PlayerCommandType::kCancel:
			message_.clear();
			break;
		case PlayerCommandType::kTargetCell:
		case PlayerCommandType::kSwitchView:
		case PlayerCommandType::kSave:
		case PlayerCommandType::kLoad:
		case PlayerCommandType::kToMenu:
		case PlayerCommandType::kExit:
			break;
	}
}

void PlayerActionController::SelectAbility(int ability_index) {
	const AbilitySet& abilities = game_.player().abilities();
	if (ability_index < abilities.size() &&
			abilities.At(ability_index).NeedsTarget()) {
		selected_ability_ = ability_index;
		message_ = messages_.DescribeTargetRequest(ability_index);
		return;
	}
	UseAbility(ability_index, std::nullopt);
}

void PlayerActionController::UseAbility(int ability_index,
		std::optional<Position> target) {
	selected_ability_.reset();
	message_ = messages_.Describe(game_.UsePlayerAbility(ability_index, target));
	EndTurnIfNothingLeft();
}

void PlayerActionController::EndTurnIfNothingLeft() {
	if (game_.EndTurnIfNoActionsLeft()) {
		message_ = messages_.DescribeAutomaticTurnEnd();
	}
}
