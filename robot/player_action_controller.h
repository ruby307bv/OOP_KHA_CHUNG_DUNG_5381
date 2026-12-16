#ifndef ROBOT_LAB_PLAYER_ACTION_CONTROLLER_H_
#define ROBOT_LAB_PLAYER_ACTION_CONTROLLER_H_

#include <optional>
#include <string>

#include "player_command.h"
#include "position.h"
#include "result_messages.h"

class Level;

class PlayerActionController {
public:
	explicit PlayerActionController(Level& game);

	void Handle(const PlayerCommand& command);

	const std::string& message() const;

	std::optional<int> selected_ability() const;

private:
	void HandleChoice(const PlayerCommand& command);
	void HandleTurnCommand(const PlayerCommand& command);
	void SelectAbility(int ability_index);
	void UseAbility(int ability_index, std::optional<Position> target);
	void EndTurnIfNothingLeft();

	Level& game_;
	ResultMessages messages_;
	std::string message_;
	std::optional<int> selected_ability_;
};

#endif
