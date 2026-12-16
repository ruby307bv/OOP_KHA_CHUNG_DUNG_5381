#ifndef ROBOT_LAB_CELL_H_
#define ROBOT_LAB_CELL_H_

#include "status_list.h"

class Robot;
class Status;

class Cell {
public:
	static constexpr int kMinTraversalDifficulty = 1;
	static constexpr int kMaxTraversalDifficulty = 5;

	Cell();

	bool IsPassable() const;
	bool IsOccupied() const;
	bool IsFree() const;
	bool HasFactory() const;
	bool IsSlow() const;
	int traversal_difficulty() const;

	Robot* occupant() const;

	bool HasStatuses() const;
	const StatusList& statuses() const;

	void SetPassable(bool passable);

	void SetTraversalDifficulty(int difficulty);

	void PlaceFactory();

	void PlaceRobot(Robot& robot);

	void RemoveRobot();

	void AddStatus(const Status& status);

	void RemoveStatus(int index);

private:
	bool passable_;
	bool has_factory_;
	int traversal_difficulty_;
	Robot* occupant_;
	StatusList statuses_;
};

#endif
