#include "main_menu.h"

#include "player_command_type.h"
#include "session_factory.h"

MainMenu::MainMenu()
		: screen_(MenuScreen::kMain),
			chosen_mode_(GameMode::kFixedLevels),
			chosen_difficulty_(DifficultyLevel::kNormal) {
}

MenuResult MainMenu::Handle(const PlayerCommand& command) {
	switch (command.type()) {
		case PlayerCommandType::kSelectSlot:
			return Choose(command.index());
		case PlayerCommandType::kLoad:
			return MenuResult::kLoadGame;
		case PlayerCommandType::kCancel:
		case PlayerCommandType::kToMenu:
			screen_ = screen_ == MenuScreen::kChooseDifficulty
					? MenuScreen::kChooseMode : MenuScreen::kMain;
			return MenuResult::kNone;
		default:
			return MenuResult::kNone;
	}
}

void MainMenu::Reset() {
	screen_ = MenuScreen::kMain;
}

std::string MainMenu::Title() const {
	switch (screen_) {
		case MenuScreen::kMain:
			return "Robot battle";
		case MenuScreen::kChooseMode:
			return "New game: choose a mode";
		case MenuScreen::kChooseDifficulty:
			return "New game: choose a difficulty";
	}
	return "";
}

std::vector<std::string> MainMenu::Options() const {
	switch (screen_) {
		case MenuScreen::kMain:
			return {"New game", "Load game", "Exit"};
		case MenuScreen::kChooseMode:
			return {"Fixed levels (from levels.txt)",
					"Random levels (" +
							std::to_string(SessionFactory::kRandomLevelCount) +
							" levels, each one harder)",
					"Endless (play until you lose)"};
		case MenuScreen::kChooseDifficulty:
			return {"Easy (weaker enemies, no extra rules)",
					"Normal (1 random extra rule)",
					"Hard (stronger enemies, 2 random extra rules)"};
	}
	return {};
}

GameMode MainMenu::chosen_mode() const {
	return chosen_mode_;
}

DifficultyLevel MainMenu::chosen_difficulty() const {
	return chosen_difficulty_;
}

MenuResult MainMenu::Choose(int option) {
	if (option < 0 || option >= static_cast<int>(Options().size())) {
		return MenuResult::kNone;
	}
	switch (screen_) {
		case MenuScreen::kMain:
			if (option == 0) {
				screen_ = MenuScreen::kChooseMode;
				return MenuResult::kNone;
			}
			return option == 1 ? MenuResult::kLoadGame : MenuResult::kExit;
		case MenuScreen::kChooseMode:
			chosen_mode_ = static_cast<GameMode>(option);
			screen_ = MenuScreen::kChooseDifficulty;
			return MenuResult::kNone;
		case MenuScreen::kChooseDifficulty:
			chosen_difficulty_ = static_cast<DifficultyLevel>(option);
			screen_ = MenuScreen::kMain;
			return MenuResult::kStartGame;
	}
	return MenuResult::kNone;
}
