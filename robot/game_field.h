#ifndef ROBOT_LAB_GAME_FIELD_H_
#define ROBOT_LAB_GAME_FIELD_H_

#include <optional>
#include <unordered_map>
#include <vector>

#include "cell.h"
#include "position.h"

class Robot;
class RobotFactory;
class Status;

class GameField {
public:
	static constexpr int kMinSize = 5;
	static constexpr int kMaxSize = 50;

	GameField(int width, int height);

	int width() const;
	int height() const;

	bool Contains(int column, int row) const;

	const Cell& CellAt(int column, int row) const;

	void SetPassable(int column, int row, bool passable);

	void SetTraversalDifficulty(int column, int row, int difficulty);

	void AddCellStatus(int column, int row, const Status& status);

	void RemoveCellStatus(int column, int row, int index);

	void PlaceFactory(const RobotFactory& factory);

	void PlaceRobot(Robot& robot, int column, int row);

	void RemoveRobot(int column, int row);

	void MoveRobot(int from_column, int from_row, int to_column, int to_row);

	std::optional<Position> FindRobot(const Robot& robot) const;

private:
	void ValidateSize(int size) const;
	int IndexOf(int column, int row) const;
	Cell& MutableCellAt(int column, int row);

	int width_;
	int height_;
	std::vector<Cell> cells_;
	std::unordered_map<const Robot*, Position> robot_positions_;
};

#endif
