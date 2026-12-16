#include "program.h"

#include <exception>
#include <random>
#include <utility>

#include "difficulty.h"
#include "game_settings.h"
#include "game_state.h"
#include "player_command_type.h"
#include "robot.h"
#include "team.h"

namespace {
constexpr const char* kLevelsPath = "levels.txt";
constexpr const char* kSavePath = "savegame.txt";
}

Program::Program(const std::string& notice,
		std::optional<unsigned int> fixed_seed)
		: session_factory_(kLevelsPath),
			save_system_(kSavePath),
			notice_(notice),
			fixed_seed_(fixed_seed),
			running_(true) {
}

void Program::Handle(const PlayerCommand& command) {
	if (command.type() == PlayerCommandType::kExit) {
		running_ = false;
		return;
	}
	if (session_ == nullptr) {
		HandleMenu(command);
	} else {
		HandleGame(command);
	}
}

bool Program::IsRunning() const {
	return running_;
}

const MainMenu& Program::menu() const {
	return menu_;
}

const GameSession* Program::session() const {
	return session_.get();
}

const std::string& Program::notice() const {
	return notice_;
}

void Program::HandleMenu(const PlayerCommand& command) {
	switch (menu_.Handle(command)) {
		case MenuResult::kStartGame:
			notice_.clear();
			StartNewGame();
			break;
		case MenuResult::kLoadGame:
			notice_.clear();
			LoadGame();
			break;
		case MenuResult::kExit:
			running_ = false;
			break;
		case MenuResult::kNone:
			break;
	}
}

void Program::HandleGame(const PlayerCommand& command) {
	switch (command.type()) {
		case PlayerCommandType::kSave:
			SaveGame();
			return;
		case PlayerCommandType::kLoad:
			LoadGame();
			return;
		case PlayerCommandType::kToMenu:
			session_.reset();
			menu_.Reset();
			notice_ = "Back in the menu.";
			return;
		default:
			notice_.clear();
			session_->Handle(command);
			return;
	}
}

void Program::StartNewGame() {
	const unsigned int seed = NextSeed();
	const GameSettings settings(menu_.chosen_mode(),
			Difficulty(menu_.chosen_difficulty(), seed), seed);
	try {
		std::unique_ptr<GameSession> session = session_factory_.Create(settings);
		session->StartNew(CreatePlayer());
		session_ = std::move(session);
	} catch (const std::exception& error) {
		notice_ = std::string("Cannot start the game: ") + error.what();
	}
}

void Program::SaveGame() {
	const std::optional<std::string> error = save_system_.Save(*session_);
	notice_ = error.value_or("Game saved to '" + save_system_.path() + "'.");
}

void Program::LoadGame() {
	std::string error;
	std::optional<LoadedGame> loaded = save_system_.Load(error);
	if (!loaded.has_value()) {
		notice_ = error;
		return;
	}
	try {
		std::unique_ptr<GameSession> session =
				session_factory_.Create(loaded->settings());
		session->Resume(loaded->level_index(), loaded->TakeLevel());
		if (!session->CanSave()) {
			throw std::runtime_error("the saved level is already finished");
		}
		session_ = std::move(session);
		notice_ = "Game loaded from '" + save_system_.path() + "'.";
	} catch (const std::exception& failure) {
		notice_ = "The save file cannot be loaded (" +
				std::string(failure.what()) + "). Nothing was changed.";
	}
}

unsigned int Program::NextSeed() const {
	return fixed_seed_.value_or(std::random_device()());
}

Robot Program::CreatePlayer() const {
	return Robot("Guardian", Team::kRed, 100, 60, 25, 15, 30, 3, 4);
}
