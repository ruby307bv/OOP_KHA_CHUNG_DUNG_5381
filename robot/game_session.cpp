#include "game_session.h"

#include <stdexcept>
#include <utility>

#include "difficulty_modifier.h"
#include "game_state.h"
#include "player_command_type.h"
#include "robot.h"

GameSession::GameSession(const GameSettings& settings)
		: settings_(settings), level_index_(0), state_(SessionState::kPlaying) {
}

void GameSession::StartNew(const Robot& player) {
	EnterLevel(0, CreateLevel(0, player));
}

void GameSession::Resume(int level_index, std::unique_ptr<Level> level) {
	const std::optional<int> count = LevelCount();
	if (level_index < 0 || (count.has_value() && level_index >= *count)) {
		throw std::invalid_argument("Saved level number is out of range");
	}
	EnterLevel(level_index, std::move(level));
}

void GameSession::Handle(const PlayerCommand& command) {
	RequireLevel();
	switch (state_) {
		case SessionState::kPlaying:
			controller_->Handle(command);
			UpdateState();
			break;
		case SessionState::kLevelPassed:
			if (command.type() == PlayerCommandType::kSelectSlot ||
					command.type() == PlayerCommandType::kEndTurn) {
				AdvanceToNextLevel();
			}
			break;
		case SessionState::kWon:
		case SessionState::kLost:
			break;
	}
}

SessionState GameSession::state() const {
	return state_;
}

const GameSettings& GameSession::settings() const {
	return settings_;
}

const Level& GameSession::level() const {
	RequireLevel();
	return *level_;
}

const PlayerActionController& GameSession::controller() const {
	RequireLevel();
	return *controller_;
}

int GameSession::level_index() const {
	return level_index_;
}

bool GameSession::CanSave() const {
	return level_ != nullptr && state_ == SessionState::kPlaying &&
			level_->state() == GameState::kInProgress;
}

void GameSession::EnterLevel(int level_index, std::unique_ptr<Level> level) {
	if (level == nullptr) {
		throw std::invalid_argument("Level must not be null");
	}
	level->Start();
	controller_.reset();
	level_ = std::move(level);
	controller_ = std::make_unique<PlayerActionController>(*level_);
	level_index_ = level_index;
	state_ = SessionState::kPlaying;
	UpdateState();
}

void GameSession::AdvanceToNextLevel() {
	Robot player = level_->player();
	player.PrepareForNextLevel(settings_.difficulty().Has(
			DifficultyModifier::kStatusesKeptBetweenLevels));
	const int next_index = level_index_ + 1;
	EnterLevel(next_index, CreateLevel(next_index, player));
}

void GameSession::UpdateState() {
	switch (level_->state()) {
		case GameState::kInProgress:
			state_ = SessionState::kPlaying;
			break;
		case GameState::kVictory:
			if (level_->HasPendingChoice()) {
				state_ = SessionState::kPlaying;
			} else {
				state_ = HasNextLevel() ? SessionState::kLevelPassed
						: SessionState::kWon;
			}
			break;
		case GameState::kDefeat:
		case GameState::kOutOfTurns:
		case GameState::kAllyDestroyed:
			state_ = SessionState::kLost;
			break;
	}
}

bool GameSession::HasNextLevel() const {
	const std::optional<int> count = LevelCount();
	return !count.has_value() || level_index_ + 1 < *count;
}

void GameSession::RequireLevel() const {
	if (level_ == nullptr) {
		throw std::logic_error("The game has not started yet");
	}
}
