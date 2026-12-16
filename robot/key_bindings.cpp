#include "key_bindings.h"

#include "direction.h"
#include "player_command_type.h"

KeyBindings::KeyBindings()
		: key_to_action_({
				{"W", InputAction::kMoveUp},
				{"S", InputAction::kMoveDown},
				{"A", InputAction::kMoveLeft},
				{"D", InputAction::kMoveRight},
				{"1", InputAction::kSlot1},
				{"2", InputAction::kSlot2},
				{"3", InputAction::kSlot3},
				{"4", InputAction::kSlot4},
				{"F1", InputAction::kItem1},
				{"F2", InputAction::kItem2},
				{"F3", InputAction::kItem3},
				{"F4", InputAction::kItem4},
				{"X", InputAction::kEndTurn},
				{"V", InputAction::kSwitchView},
				{"Escape", InputAction::kCancel},
				{"F5", InputAction::kSave},
				{"F9", InputAction::kLoad},
				{"Q", InputAction::kToMenu}}) {
}

std::optional<std::string> KeyBindings::LoadFromFile(const std::string& path,
		const std::set<std::string>& known_keys) {
	const std::vector<std::string> lines =
			file_reader_.ReadMeaningfulLines(path);
	if (lines.empty()) {
		return "Controls file '" + path +
				"' is missing or empty. Default controls are used.";
	}
	std::map<std::string, InputAction> loaded;
	const std::optional<std::string> error = Parse(lines, known_keys, loaded);
	if (error.has_value()) {
		return "Controls file '" + path + "': " + *error +
				" Default controls are used.";
	}
	key_to_action_ = loaded;
	return std::nullopt;
}

std::optional<PlayerCommand> KeyBindings::CommandFor(
		const std::string& key_name) const {
	const auto found = key_to_action_.find(key_name);
	if (found == key_to_action_.end()) {
		return std::nullopt;
	}
	return CommandOf(found->second);
}

std::string KeyBindings::HintText() const {
	return KeyFor(InputAction::kMoveUp) + KeyFor(InputAction::kMoveLeft) +
			KeyFor(InputAction::kMoveDown) + KeyFor(InputAction::kMoveRight) +
			" move | " + KeyFor(InputAction::kSlot1) + "-" +
			KeyFor(InputAction::kSlot4) + " ability | " + KeyFor(InputAction::kItem1) +
			"-" + KeyFor(InputAction::kItem4) + " item | " +
			KeyFor(InputAction::kEndTurn) + " end turn | " +
			KeyFor(InputAction::kSwitchView) + " view | " +
			KeyFor(InputAction::kCancel) + " cancel | " + KeyFor(InputAction::kSave) +
			" save | " + KeyFor(InputAction::kLoad) + " load | " +
			KeyFor(InputAction::kToMenu) + " menu";
}

std::vector<InputAction> KeyBindings::AllActions() const {
	return {InputAction::kMoveUp, InputAction::kMoveDown, InputAction::kMoveLeft,
			InputAction::kMoveRight, InputAction::kSlot1, InputAction::kSlot2,
			InputAction::kSlot3, InputAction::kSlot4, InputAction::kItem1,
			InputAction::kItem2, InputAction::kItem3, InputAction::kItem4,
			InputAction::kEndTurn, InputAction::kSwitchView, InputAction::kCancel,
			InputAction::kSave, InputAction::kLoad, InputAction::kToMenu};
}

std::string KeyBindings::ActionName(InputAction action) const {
	switch (action) {
		case InputAction::kMoveUp:
			return "move_up";
		case InputAction::kMoveDown:
			return "move_down";
		case InputAction::kMoveLeft:
			return "move_left";
		case InputAction::kMoveRight:
			return "move_right";
		case InputAction::kSlot1:
			return "slot_1";
		case InputAction::kSlot2:
			return "slot_2";
		case InputAction::kSlot3:
			return "slot_3";
		case InputAction::kSlot4:
			return "slot_4";
		case InputAction::kItem1:
			return "item_1";
		case InputAction::kItem2:
			return "item_2";
		case InputAction::kItem3:
			return "item_3";
		case InputAction::kItem4:
			return "item_4";
		case InputAction::kEndTurn:
			return "end_turn";
		case InputAction::kSwitchView:
			return "switch_view";
		case InputAction::kCancel:
			return "cancel";
		case InputAction::kSave:
			return "save";
		case InputAction::kLoad:
			return "load";
		case InputAction::kToMenu:
			return "menu";
	}
	return "";
}

std::optional<InputAction> KeyBindings::ActionNamed(
		const std::string& name) const {
	for (InputAction action : AllActions()) {
		if (ActionName(action) == name) {
			return action;
		}
	}
	return std::nullopt;
}

PlayerCommand KeyBindings::CommandOf(InputAction action) const {
	const Direction none = Direction::kNone;
	switch (action) {
		case InputAction::kMoveUp:
			return PlayerCommand(PlayerCommandType::kMove, Direction::kUp);
		case InputAction::kMoveDown:
			return PlayerCommand(PlayerCommandType::kMove, Direction::kDown);
		case InputAction::kMoveLeft:
			return PlayerCommand(PlayerCommandType::kMove, Direction::kLeft);
		case InputAction::kMoveRight:
			return PlayerCommand(PlayerCommandType::kMove, Direction::kRight);
		case InputAction::kSlot1:
		case InputAction::kSlot2:
		case InputAction::kSlot3:
		case InputAction::kSlot4:
			return PlayerCommand(PlayerCommandType::kSelectSlot, none,
					static_cast<int>(action) - static_cast<int>(InputAction::kSlot1));
		case InputAction::kItem1:
		case InputAction::kItem2:
		case InputAction::kItem3:
		case InputAction::kItem4:
			return PlayerCommand(PlayerCommandType::kUseItem, none,
					static_cast<int>(action) - static_cast<int>(InputAction::kItem1));
		case InputAction::kEndTurn:
			return PlayerCommand(PlayerCommandType::kEndTurn);
		case InputAction::kSwitchView:
			return PlayerCommand(PlayerCommandType::kSwitchView);
		case InputAction::kCancel:
			return PlayerCommand(PlayerCommandType::kCancel);
		case InputAction::kSave:
			return PlayerCommand(PlayerCommandType::kSave);
		case InputAction::kLoad:
			return PlayerCommand(PlayerCommandType::kLoad);
		case InputAction::kToMenu:
			return PlayerCommand(PlayerCommandType::kToMenu);
	}
	return PlayerCommand(PlayerCommandType::kCancel);
}

std::string KeyBindings::KeyFor(InputAction action) const {
	for (const auto& [key, bound_action] : key_to_action_) {
		if (bound_action == action) {
			return key;
		}
	}
	return "?";
}

std::optional<std::string> KeyBindings::Parse(
		const std::vector<std::string>& lines,
		const std::set<std::string>& known_keys,
		std::map<std::string, InputAction>& result) const {
	std::set<InputAction> bound_actions;
	for (const std::string& line : lines) {
		const std::optional<std::string> error =
				ParseLine(line, known_keys, result, bound_actions);
		if (error.has_value()) {
			return error;
		}
	}
	for (InputAction action : AllActions()) {
		if (bound_actions.count(action) == 0) {
			return "no key for '" + ActionName(action) + "'.";
		}
	}
	return std::nullopt;
}

std::optional<std::string> KeyBindings::ParseLine(const std::string& line,
		const std::set<std::string>& known_keys,
		std::map<std::string, InputAction>& result,
		std::set<InputAction>& bound_actions) const {
	const std::size_t separator = line.find('=');
	if (separator == std::string::npos) {
		return "line '" + line + "' has no '='.";
	}
	const std::string action_name = file_reader_.Trim(line.substr(0, separator));
	const std::string key = file_reader_.Trim(line.substr(separator + 1));
	const std::optional<InputAction> action = ActionNamed(action_name);
	if (!action.has_value()) {
		return "unknown command '" + action_name + "'.";
	}
	if (known_keys.count(key) == 0) {
		return "unknown key '" + key + "'.";
	}
	if (bound_actions.count(*action) != 0) {
		return "command '" + action_name + "' has several keys.";
	}
	if (result.count(key) != 0) {
		return "key '" + key + "' is used for several commands.";
	}
	result[key] = *action;
	bound_actions.insert(*action);
	return std::nullopt;
}
