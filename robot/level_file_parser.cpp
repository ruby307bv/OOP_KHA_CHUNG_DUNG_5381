#include "level_file_parser.h"

#include <stdexcept>
#include <utility>

#include "difficulty.h"
#include "game_field.h"
#include "item_catalog.h"
#include "level.h"
#include "random_generator.h"
#include "robot.h"
#include "robot_factory.h"
#include "status_kind.h"
#include "team.h"

LevelFileParser::LevelFileParser()
		: status_generator_(CellStatusGenerator::kDefaultOneStatusPercent,
				CellStatusGenerator::kDefaultTwoStatusesPercent) {
}

std::unique_ptr<Level> LevelFileParser::Parse(
		const std::vector<std::string>& lines, const Robot& player,
		unsigned int seed, const Difficulty& difficulty) const {
	std::vector<std::string> map_lines;
	std::vector<std::string> status_lines;
	std::vector<std::string> entity_lines;
	std::optional<Position> start;
	std::optional<int> turns;
	bool reading_map = false;
	for (const std::string& line : lines) {
		std::istringstream stream(line);
		std::string keyword;
		if (!(stream >> keyword) || keyword[0] == '#') {
			continue;
		}
		if (reading_map) {
			if (keyword == "end_map") {
				reading_map = false;
			} else {
				map_lines.push_back(keyword);
			}
		} else if (keyword == "map") {
			reading_map = true;
		} else if (keyword == "turns") {
			turns = ParseInt(stream);
		} else if (keyword == "player") {
			start = ParsePosition(stream);
		} else if (keyword == "cell_status") {
			status_lines.push_back(line);
		} else if (keyword == "enemy" || keyword == "ally" ||
				keyword == "factory") {
			entity_lines.push_back(line);
		} else {
			throw std::runtime_error("unknown line '" + line + "'");
		}
	}
	if (reading_map) {
		throw std::runtime_error("map has no end_map line");
	}
	if (!start.has_value()) {
		throw std::runtime_error("player position is missing");
	}

	GameField field = ParseMap(map_lines);
	for (const std::string& line : status_lines) {
		std::istringstream stream(line);
		ParseWord(stream);
		ParseCellStatus(stream, field);
	}

	auto level = std::make_unique<Level>(std::move(field), player, *start, seed,
			difficulty);
	for (const std::string& line : entity_lines) {
		std::istringstream stream(line);
		const std::string keyword = ParseWord(stream);
		ParseEntity(keyword, stream, *level, difficulty);
	}
	AddDifficultyFactories(*level, seed, difficulty);
	if (level->LivingAllies().size() != 1) {
		throw std::runtime_error("level must have exactly one ally");
	}
	if (level->LivingEnemies().empty() && level->factories().empty()) {
		throw std::runtime_error("level has no enemies");
	}
	if (turns.has_value()) {
		level->SetTurnLimit(*turns);
	}
	return level;
}

void LevelFileParser::AddDifficultyFactories(Level& level, unsigned int seed,
		const Difficulty& difficulty) const {
	RandomGenerator random(seed);
	Robot drone("Drone", Team::kBlue, 20, 20, 5, 5, 30, 4, 3);
	difficulty.Strengthen(drone);
	factory_placer_.Place(level, difficulty.ExtraFactoryCount(),
			kExtraFactoryInterval, drone, random);
}

GameField LevelFileParser::ParseMap(
		const std::vector<std::string>& map_lines) const {
	if (map_lines.empty()) {
		throw std::runtime_error("map is missing");
	}
	const int height = static_cast<int>(map_lines.size());
	const int width = static_cast<int>(map_lines[0].size());
	if (width > Level::kMaxWidth || height > Level::kMaxHeight) {
		throw std::runtime_error("map is larger than " +
				std::to_string(Level::kMaxWidth) + "x" +
				std::to_string(Level::kMaxHeight));
	}
	GameField field(width, height);
	for (int row = 0; row < height; ++row) {
		if (static_cast<int>(map_lines[row].size()) != width) {
			throw std::runtime_error("map rows have different lengths");
		}
		for (int column = 0; column < width; ++column) {
			const char symbol = map_lines[row][column];
			if (symbol == '#') {
				field.SetPassable(column, row, false);
			} else if (symbol >= '2' && symbol <= '5') {
				field.SetTraversalDifficulty(column, row, symbol - '0');
			} else if (symbol != '.') {
				throw std::runtime_error(
						std::string("unknown map symbol '") + symbol + "'");
			}
		}
	}
	return field;
}

void LevelFileParser::ParseCellStatus(std::istringstream& stream,
		GameField& field) const {
	const Position cell = ParsePosition(stream);
	const std::string name = ParseWord(stream);
	if (!field.Contains(cell.column(), cell.row())) {
		throw std::runtime_error("cell_status is outside the map");
	}
	const std::optional<ItemKind> item = ItemCatalog().KindNamed(name);
	if (item.has_value()) {
		field.AddCellStatus(cell.column(), cell.row(),
				*status_generator_.CreateItemPickup(*item));
		return;
	}
	StatusKind kind;
	if (name == "slow") {
		kind = StatusKind::kSlow;
	} else if (name == "overload") {
		kind = StatusKind::kOverload;
	} else if (name == "burn") {
		kind = StatusKind::kBurn;
	} else if (name == "shield") {
		kind = StatusKind::kShield;
	} else {
		throw std::runtime_error("unknown cell status '" + name + "'");
	}
	RandomGenerator unused_random(0);
	field.AddCellStatus(cell.column(), cell.row(),
			*status_generator_.CreateStatus(kind, unused_random));
}

void LevelFileParser::ParseEntity(const std::string& keyword,
		std::istringstream& stream, Level& level,
		const Difficulty& difficulty) const {
	if (keyword == "factory") {
		const Position top_left = ParsePosition(stream);
		const int interval = ParseInt(stream);
		const std::string name = ParseWord(stream);
		Robot blueprint = ParseRobot(name, true, stream);
		difficulty.Strengthen(blueprint);
		level.AddFactory(RobotFactory(top_left, interval, blueprint));
		return;
	}
	const std::string name = ParseWord(stream);
	const Position position = ParsePosition(stream);
	const bool enemy = keyword == "enemy";
	Robot robot = ParseRobot(name, enemy, stream);
	if (enemy) {
		difficulty.Strengthen(robot);
		level.AddEnemy(robot, position);
	} else {
		level.AddAlly(robot, position);
	}
}

Robot LevelFileParser::ParseRobot(const std::string& name, bool enemy,
		std::istringstream& stream) const {
	const int health = ParseInt(stream);
	const int max_health = ParseInt(stream);
	const int max_energy = ParseInt(stream);
	const int attack = ParseInt(stream);
	const int heal = ParseInt(stream);
	const int experience = ParseInt(stream);
	const int speed = ParseInt(stream);
	const int vision = ParseInt(stream);
	if (health <= 0 || health > max_health) {
		throw std::runtime_error("robot '" + name + "' has invalid health");
	}
	Robot robot(name, enemy ? Team::kBlue : Team::kRed, max_health, max_energy,
			attack, heal, experience, speed, vision);
	robot.TakeDamage(max_health - health);
	return robot;
}

Position LevelFileParser::ParsePosition(std::istringstream& stream) const {
	const int column = ParseInt(stream);
	const int row = ParseInt(stream);
	return Position(column, row);
}

int LevelFileParser::ParseInt(std::istringstream& stream) const {
	int value = 0;
	if (!(stream >> value)) {
		throw std::runtime_error("a number is expected");
	}
	return value;
}

std::string LevelFileParser::ParseWord(std::istringstream& stream) const {
	std::string word;
	if (!(stream >> word)) {
		throw std::runtime_error("a word is expected");
	}
	return word;
}
