#ifndef ROBOT_LAB_LEVEL_H_
#define ROBOT_LAB_LEVEL_H_

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "ability_catalog.h"
#include "ability_kind.h"
#include "ability_result.h"
#include "ability_reward_system.h"
#include "ability_system.h"
#include "cell_status_generator.h"
#include "difficulty.h"
#include "direction.h"
#include "enemy_controller.h"
#include "game_field.h"
#include "game_state.h"
#include "move_result.h"
#include "movement_system.h"
#include "position.h"
#include "random_generator.h"
#include "robot.h"
#include "robot_factory.h"
#include "visibility_system.h"

class Level {
public:
	static constexpr int kMaxWidth = 14;
	static constexpr int kMaxHeight = 10;

	Level(GameField field, const Robot& player, Position player_position,
			unsigned int seed, const Difficulty& difficulty);

	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;

	void AddEnemy(const Robot& enemy, Position position);

	void AddAlly(const Robot& ally, Position position);

	void AddFactory(const RobotFactory& factory);

	void SetTurnLimit(int max_turns);

	void Start();

	MoveResult MovePlayer(Direction direction);
	AbilityResult UsePlayerAbility(int ability_index,
			std::optional<Position> target);
	bool UsePlayerItem(int item_index);

	void EndPlayerTurn();

	bool EndTurnIfNoActionsLeft();

	bool HasPendingChoice() const;
	std::string ChoiceTitle() const;
	std::vector<std::string> ChoiceOptions() const;
	bool ChooseOption(int index);

	bool CanPlayerAct() const;
	bool PlayerHasActionsLeft() const;

	const GameField& field() const;
	const Robot& player() const;
	const VisibilitySystem& visibility() const;
	int turn_number() const;

	std::optional<int> turn_limit() const;
	GameState state() const;
	const Difficulty& difficulty() const;

	std::vector<const Robot*> LivingEnemies() const;
	std::vector<const Robot*> LivingAllies() const;
	const std::vector<RobotFactory>& factories() const;
	int abilities_used_this_turn() const;
	std::string RandomState() const;

	void RestoreProgress(int turn_number, int abilities_used_this_turn,
			const std::string& random_state);
	void MarkDiscovered(int column, int row);

private:
	static constexpr int kEnergyRestoredPerTurn = 10;

	void RequirePlayerCanAct() const;
	void AfterPlayerAction();
	void MoveEnemies(bool one_step);
	void RunFactories();
	void ProcessStatuses();
	void RemoveDestroyedRobots();
	void RestoreRobots();
	void UpdateState();
	bool AllEnemiesDestroyed() const;
	bool AnyAllyDestroyed() const;
	bool CanUseMoreAbilities() const;
	void ApplyTurnStartRules();
	void ValidateSize() const;
	std::vector<const Robot*> Living(
			const std::vector<std::unique_ptr<Robot>>& robots) const;
	void ValidateEnemy(const Robot& enemy) const;
	AbilityKind RandomEnemyAbility();

	std::vector<Robot*> AllRobots();

	Robot& PlaceNewRobot(std::vector<std::unique_ptr<Robot>>& robots,
			const Robot& robot, Position position);
	void RestoreRobot(Robot& robot);

	Difficulty difficulty_;
	RandomGenerator random_;
	GameField field_;
	Robot player_;

	std::vector<std::unique_ptr<Robot>> enemies_;
	std::vector<std::unique_ptr<Robot>> allies_;
	std::vector<RobotFactory> factories_;
	MovementSystem movement_system_;
	AbilitySystem ability_system_;
	EnemyController enemy_controller_;
	VisibilitySystem visibility_;
	AbilityCatalog ability_catalog_;
	AbilityRewardSystem reward_system_;
	CellStatusGenerator status_generator_;
	int turn_number_;
	int abilities_used_this_turn_;
	std::optional<int> turn_limit_;
	GameState state_;
};

#endif
