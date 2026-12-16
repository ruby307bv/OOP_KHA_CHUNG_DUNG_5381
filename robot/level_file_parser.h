#ifndef ROBOT_LAB_LEVEL_FILE_PARSER_H_
#define ROBOT_LAB_LEVEL_FILE_PARSER_H_

#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "cell_status_generator.h"
#include "factory_placer.h"
#include "position.h"

class Difficulty;
class GameField;
class Level;
class Robot;

class LevelFileParser {
public:
	LevelFileParser();

	std::unique_ptr<Level> Parse(const std::vector<std::string>& lines,
			const Robot& player, unsigned int seed,
			const Difficulty& difficulty) const;

private:
	GameField ParseMap(const std::vector<std::string>& map_lines) const;
	void ParseCellStatus(std::istringstream& stream, GameField& field) const;
	void ParseEntity(const std::string& keyword, std::istringstream& stream,
			Level& level, const Difficulty& difficulty) const;
	Robot ParseRobot(const std::string& name, bool enemy,
			std::istringstream& stream) const;
	Position ParsePosition(std::istringstream& stream) const;
	int ParseInt(std::istringstream& stream) const;
	std::string ParseWord(std::istringstream& stream) const;

	void AddDifficultyFactories(Level& level, unsigned int seed,
			const Difficulty& difficulty) const;

	static constexpr int kExtraFactoryInterval = 6;

	CellStatusGenerator status_generator_;
	FactoryPlacer factory_placer_;
};

#endif
