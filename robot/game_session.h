#ifndef ROBOT_LAB_GAME_SESSION_H_
#define ROBOT_LAB_GAME_SESSION_H_

#include <memory>
#include <optional>

#include "game_settings.h"
#include "level.h"
#include "player_action_controller.h"
#include "player_command.h"
#include "session_state.h"

class Robot;

class GameSession {
public:
	explicit GameSession(const GameSettings& settings);
	virtual ~GameSession() = default;

	GameSession(const GameSession&) = delete;
	GameSession& operator=(const GameSession&) = delete;

	void StartNew(const Robot& player);

	void Resume(int level_index, std::unique_ptr<Level> level);

	void Handle(const PlayerCommand& command);

	SessionState state() const;
	const GameSettings& settings() const;
	const Level& level() const;
	const PlayerActionController& controller() const;
	int level_index() const;

	virtual std::optional<int> LevelCount() const = 0;

	bool CanSave() const;

private:
	virtual std::unique_ptr<Level> CreateLevel(int level_index,
			const Robot& player) const = 0;

	void EnterLevel(int level_index, std::unique_ptr<Level> level);
	void AdvanceToNextLevel();
	void UpdateState();
	bool HasNextLevel() const;
	void RequireLevel() const;

	GameSettings settings_;
	int level_index_;
	std::unique_ptr<Level> level_;
	std::unique_ptr<PlayerActionController> controller_;
	SessionState state_;
};

#endif
