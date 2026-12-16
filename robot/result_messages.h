#ifndef ROBOT_LAB_RESULT_MESSAGES_H_
#define ROBOT_LAB_RESULT_MESSAGES_H_

#include <string>

#include "ability_result.h"
#include "game_state.h"
#include "move_result.h"

class ResultMessages {
public:
	std::string Describe(MoveResult result) const;
	std::string Describe(AbilityResult result) const;
	std::string Describe(GameState state) const;
	std::string DescribeItem(bool used) const;
	std::string DescribeInvalidChoice() const;
	std::string DescribeTargetRequest(int ability_index) const;
	std::string DescribeAutomaticTurnEnd() const;
};

#endif
