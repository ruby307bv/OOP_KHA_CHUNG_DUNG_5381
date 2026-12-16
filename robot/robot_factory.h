#ifndef ROBOT_LAB_ROBOT_FACTORY_H_
#define ROBOT_LAB_ROBOT_FACTORY_H_

#include <optional>

#include "position.h"
#include "robot.h"

class GameField;

class RobotFactory {
public:
	static constexpr int kSize = 2;

	RobotFactory(Position top_left, int spawn_interval, const Robot& blueprint);

	const Position& top_left() const;
	int spawn_interval() const;
	const Robot& blueprint() const;

	bool Covers(int column, int row) const;

	void AdvanceTurn();
	bool IsReady() const;

	int turns_since_spawn() const;
	void RestoreProgress(int turns_since_spawn);

	std::optional<Position> FindSpawnPosition(const GameField& field) const;

	Robot Produce();

private:
	Position top_left_;
	int spawn_interval_;
	int turns_since_spawn_;
	Robot blueprint_;
};

#endif
