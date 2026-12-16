#ifndef ROBOT_LAB_MAIN_MENU_H_
#define ROBOT_LAB_MAIN_MENU_H_

#include <string>
#include <vector>

#include "difficulty_level.h"
#include "game_mode.h"
#include "menu_result.h"
#include "menu_screen.h"
#include "player_command.h"

class MainMenu {
public:
	MainMenu();

	MenuResult Handle(const PlayerCommand& command);

	void Reset();

	std::string Title() const;
	std::vector<std::string> Options() const;

	GameMode chosen_mode() const;
	DifficultyLevel chosen_difficulty() const;

private:
	MenuResult Choose(int option);

	MenuScreen screen_;
	GameMode chosen_mode_;
	DifficultyLevel chosen_difficulty_;
};

#endif
