#ifndef ROBOT_LAB_VISIBILITY_SYSTEM_H_
#define ROBOT_LAB_VISIBILITY_SYSTEM_H_

#include <optional>
#include <vector>

#include "position.h"

class GameField;
class Robot;

class VisibilitySystem {
public:
	VisibilitySystem(const GameField& field, const Robot& observer);

	void Update();

	bool IsVisible(int column, int row) const;

	bool IsRemembered(int column, int row) const;

	bool IsDiscovered(int column, int row) const;
	void MarkDiscovered(int column, int row);

private:
	int IndexOf(int column, int row) const;

	const GameField& field_;
	const Robot& observer_;
	std::optional<Position> observer_position_;

	std::vector<bool> discovered_;
};

#endif
