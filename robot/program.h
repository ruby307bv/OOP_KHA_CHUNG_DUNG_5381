#ifndef ROBOT_LAB_PROGRAM_H_
#define ROBOT_LAB_PROGRAM_H_

#include <memory>
#include <optional>
#include <string>

#include "game_session.h"
#include "main_menu.h"
#include "player_command.h"
#include "save_system.h"
#include "session_factory.h"

class Robot;

class Program {
public:
	Program(const std::string& notice, std::optional<unsigned int> fixed_seed);

	void Handle(const PlayerCommand& command);

	bool IsRunning() const;
	const MainMenu& menu() const;
	const GameSession* session() const;
	const std::string& notice() const;

private:
	void HandleMenu(const PlayerCommand& command);
	void HandleGame(const PlayerCommand& command);
	void StartNewGame();
	void SaveGame();
	void LoadGame();
	unsigned int NextSeed() const;
	Robot CreatePlayer() const;

	MainMenu menu_;
	SessionFactory session_factory_;
	SaveSystem save_system_;
	std::unique_ptr<GameSession> session_;
	std::string notice_;
	std::optional<unsigned int> fixed_seed_;
	bool running_;
};

#endif
