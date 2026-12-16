#include "level.h"

#include <stdexcept>
#include <utility>

#include "ability.h"
#include "ability_set.h"
#include "inventory.h"

Level::Level(GameField field, const Robot& player, Position player_position,
		unsigned int seed, const Difficulty& difficulty)
		: difficulty_(difficulty),
			random_(seed),
			field_(std::move(field)),
			player_(player),
			movement_system_(field_, random_),
			ability_system_(field_, movement_system_),
			enemy_controller_(field_, movement_system_, ability_system_),
			visibility_(field_, player_),
			reward_system_(ability_catalog_,
					!difficulty.Has(DifficultyModifier::kNoAbilityUpgrades)),
			status_generator_(CellStatusGenerator::kDefaultOneStatusPercent,
					CellStatusGenerator::kDefaultTwoStatusesPercent),
			turn_number_(1),
			abilities_used_this_turn_(0),
			turn_limit_(std::nullopt),
			state_(GameState::kInProgress) {
	ValidateSize();
	player_.GiveInventory();
	field_.PlaceRobot(player_, player_position.column(), player_position.row());
}

void Level::AddEnemy(const Robot& enemy, Position position) {
	ValidateEnemy(enemy);
	Robot& placed = PlaceNewRobot(enemies_, enemy, position);
	if (placed.abilities().IsEmpty()) {
		placed.LearnAbility(ability_catalog_.Create(RandomEnemyAbility()));
	}
}

void Level::AddAlly(const Robot& ally, Position position) {
	if (!ally.IsAllyOf(player_)) {
		throw std::invalid_argument("Ally must be on the player's team");
	}
	PlaceNewRobot(allies_, ally, position);
}

void Level::AddFactory(const RobotFactory& factory) {
	ValidateEnemy(factory.blueprint());
	field_.PlaceFactory(factory);
	factories_.push_back(factory);
}

void Level::SetTurnLimit(int max_turns) {
	if (max_turns < turn_number_) {
		throw std::invalid_argument("Turn limit must not be below current turn");
	}
	turn_limit_ = max_turns;
}

void Level::Start() {
	visibility_.Update();
	UpdateState();
}

MoveResult Level::MovePlayer(Direction direction) {
	RequirePlayerCanAct();
	const MoveResult result = movement_system_.Move(player_, direction);
	if (result == MoveResult::kMoved || result == MoveResult::kInteracted) {
		MoveEnemies(true);
	}
	AfterPlayerAction();
	return result;
}

AbilityResult Level::UsePlayerAbility(int ability_index,
		std::optional<Position> target) {
	RequirePlayerCanAct();
	if (!CanUseMoreAbilities()) {
		return AbilityResult::kTurnLimitReached;
	}
	const AbilityResult result =
			ability_system_.Use(player_, ability_index, target);
	if (result == AbilityResult::kUsed) {
		++abilities_used_this_turn_;
	}
	AfterPlayerAction();
	return result;
}

bool Level::UsePlayerItem(int item_index) {
	RequirePlayerCanAct();
	const bool used = player_.UseItem(item_index);
	AfterPlayerAction();
	return used;
}

void Level::EndPlayerTurn() {
	RequirePlayerCanAct();
	MoveEnemies(false);
	RunFactories();
	ProcessStatuses();
	RemoveDestroyedRobots();
	RestoreRobots();
	ApplyTurnStartRules();
	visibility_.Update();
	UpdateState();
	if (state_ != GameState::kInProgress) {
		return;
	}

	if (turn_limit_.has_value() && turn_number_ == *turn_limit_) {
		state_ = GameState::kOutOfTurns;
		return;
	}
	++turn_number_;
}

bool Level::EndTurnIfNoActionsLeft() {
	if (!CanPlayerAct() || PlayerHasActionsLeft()) {
		return false;
	}
	EndPlayerTurn();
	return true;
}

bool Level::HasPendingChoice() const {
	const bool can_choose =
			state_ == GameState::kInProgress || state_ == GameState::kVictory;
	return can_choose && reward_system_.HasPendingChoice(player_);
}

std::string Level::ChoiceTitle() const {
	return reward_system_.ChoiceTitle(player_);
}

std::vector<std::string> Level::ChoiceOptions() const {
	return reward_system_.ChoiceOptions(player_);
}

bool Level::ChooseOption(int index) {
	if (!HasPendingChoice()) {
		return false;
	}
	return reward_system_.ApplyChoice(player_, index);
}

bool Level::CanPlayerAct() const {
	return state_ == GameState::kInProgress && !HasPendingChoice();
}

const GameField& Level::field() const {
	return field_;
}

const Robot& Level::player() const {
	return player_;
}

const VisibilitySystem& Level::visibility() const {
	return visibility_;
}

int Level::turn_number() const {
	return turn_number_;
}

std::optional<int> Level::turn_limit() const {
	return turn_limit_;
}

GameState Level::state() const {
	return state_;
}

const Difficulty& Level::difficulty() const {
	return difficulty_;
}

std::vector<const Robot*> Level::LivingEnemies() const {
	return Living(enemies_);
}

std::vector<const Robot*> Level::LivingAllies() const {
	return Living(allies_);
}

const std::vector<RobotFactory>& Level::factories() const {
	return factories_;
}

int Level::abilities_used_this_turn() const {
	return abilities_used_this_turn_;
}

std::string Level::RandomState() const {
	return random_.State();
}

void Level::RestoreProgress(int turn_number, int abilities_used_this_turn,
		const std::string& random_state) {
	if (turn_number < 1 || abilities_used_this_turn < 0 ||
			(turn_limit_.has_value() && turn_number > *turn_limit_)) {
		throw std::invalid_argument("Saved turn data is invalid");
	}
	random_.RestoreState(random_state);
	turn_number_ = turn_number;
	abilities_used_this_turn_ = abilities_used_this_turn;
}

void Level::MarkDiscovered(int column, int row) {
	visibility_.MarkDiscovered(column, row);
}

void Level::RequirePlayerCanAct() const {
	if (!CanPlayerAct()) {
		throw std::logic_error("The player cannot act now");
	}
}

void Level::AfterPlayerAction() {
	RemoveDestroyedRobots();
	visibility_.Update();
	UpdateState();
}

bool Level::PlayerHasActionsLeft() const {
	if (player_.CanMove()) {
		return true;
	}
	const Inventory* inventory = player_.inventory();
	if (inventory != nullptr && !inventory->IsEmpty()) {
		return true;
	}
	if (!CanUseMoreAbilities()) {
		return false;
	}
	const AbilitySet& abilities = player_.abilities();
	for (int index = 0; index < abilities.size(); ++index) {
		if (abilities.At(index).EnergyCost() <= player_.energy().current()) {
			return true;
		}
	}
	return false;
}

void Level::MoveEnemies(bool one_step) {
	for (const std::unique_ptr<Robot>& enemy : enemies_) {
		if (!player_.IsAlive() || AnyAllyDestroyed()) {
			return;
		}
		if (!enemy->IsAlive()) {
			continue;
		}
		EnemyController::Targets targets = {&player_};
		const std::vector<const Robot*> allies = LivingAllies();
		targets.insert(targets.end(), allies.begin(), allies.end());
		if (one_step) {
			enemy_controller_.TakeStep(*enemy, targets);
		} else {
			enemy_controller_.TakeTurn(*enemy, targets);
		}
	}
}

void Level::RunFactories() {
	for (RobotFactory& factory : factories_) {
		factory.AdvanceTurn();
		if (!factory.IsReady()) {
			continue;
		}

		const std::optional<Position> spawn_position =
				factory.FindSpawnPosition(field_);
		if (spawn_position.has_value()) {
			AddEnemy(factory.Produce(), *spawn_position);
		}
	}
}

void Level::ProcessStatuses() {
	for (Robot* robot : AllRobots()) {
		robot->ProcessTurnEnd();
	}
}

void Level::RemoveDestroyedRobots() {
	for (Robot* robot : AllRobots()) {
		if (robot == &player_ || robot->IsAlive()) {
			continue;
		}
		const std::optional<Position> position = field_.FindRobot(*robot);
		if (position.has_value()) {
			field_.RemoveRobot(position->column(), position->row());
		}
	}
}

void Level::RestoreRobots() {
	for (Robot* robot : AllRobots()) {
		RestoreRobot(*robot);
	}
}

void Level::RestoreRobot(Robot& robot) {
	robot.RestoreEnergy(kEnergyRestoredPerTurn);
	robot.ResetMovement();
}

void Level::UpdateState() {
	if (!player_.IsAlive()) {
		state_ = GameState::kDefeat;
	} else if (AnyAllyDestroyed()) {
		state_ = GameState::kAllyDestroyed;
	} else if (AllEnemiesDestroyed()) {
		state_ = GameState::kVictory;
	}
}

bool Level::AllEnemiesDestroyed() const {
	for (const std::unique_ptr<Robot>& enemy : enemies_) {
		if (enemy->IsAlive()) {
			return false;
		}
	}
	return true;
}

bool Level::AnyAllyDestroyed() const {
	for (const std::unique_ptr<Robot>& ally : allies_) {
		if (!ally->IsAlive()) {
			return true;
		}
	}
	return false;
}

bool Level::CanUseMoreAbilities() const {
	return !difficulty_.Has(DifficultyModifier::kOneAbilityPerTurn) ||
			abilities_used_this_turn_ == 0;
}

void Level::ApplyTurnStartRules() {
	abilities_used_this_turn_ = 0;
	if (difficulty_.Has(DifficultyModifier::kRandomStatusEachTurn)) {
		player_.ApplyStatus(*status_generator_.CreateRandomEffect(random_));
	}
}

void Level::ValidateSize() const {
	if (field_.width() > kMaxWidth || field_.height() > kMaxHeight) {
		throw std::invalid_argument("Level field is too large");
	}
}

std::vector<const Robot*> Level::Living(
		const std::vector<std::unique_ptr<Robot>>& robots) const {
	std::vector<const Robot*> living;
	for (const std::unique_ptr<Robot>& robot : robots) {
		if (robot->IsAlive()) {
			living.push_back(robot.get());
		}
	}
	return living;
}

void Level::ValidateEnemy(const Robot& enemy) const {
	if (enemy.IsAllyOf(player_)) {
		throw std::invalid_argument("Enemy must be on the other team");
	}
}

AbilityKind Level::RandomEnemyAbility() {
	return random_.NextInt(0, 1) == 0 ? AbilityKind::kHeal : AbilityKind::kTeleport;
}

std::vector<Robot*> Level::AllRobots() {
	std::vector<Robot*> robots = {&player_};
	for (const std::unique_ptr<Robot>& enemy : enemies_) {
		robots.push_back(enemy.get());
	}
	for (const std::unique_ptr<Robot>& ally : allies_) {
		robots.push_back(ally.get());
	}
	return robots;
}

Robot& Level::PlaceNewRobot(std::vector<std::unique_ptr<Robot>>& robots,
		const Robot& robot, Position position) {
	auto new_robot = std::make_unique<Robot>(robot);

	field_.PlaceRobot(*new_robot, position.column(), position.row());
	robots.push_back(std::move(new_robot));
	return *robots.back();
}
