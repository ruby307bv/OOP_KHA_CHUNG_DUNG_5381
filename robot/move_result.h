#ifndef ROBOT_LAB_MOVE_RESULT_H_
#define ROBOT_LAB_MOVE_RESULT_H_

enum class MoveResult {
	kMoved,
	kStayed,
	kBlocked,
	kInteracted,
	kNoMovementLeft,
	kSlowed
};

#endif
