#ifndef ROBOT_LAB_POSITION_H_
#define ROBOT_LAB_POSITION_H_

#include "direction.h"

class Position {
public:
	Position(int column, int row);

	int column() const;
	int row() const;

	Position Shifted(Direction direction) const;

	int DistanceTo(const Position& other) const;

private:
	int column_;
	int row_;
};

#endif
