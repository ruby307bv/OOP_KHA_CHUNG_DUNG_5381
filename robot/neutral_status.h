#ifndef ROBOT_LAB_NEUTRAL_STATUS_H_
#define ROBOT_LAB_NEUTRAL_STATUS_H_

#include "status.h"

class NeutralStatus : public Status {
public:
	void Stack(const Status& other) override;
	void OnApplied(Robot& robot) override;
	void OnTurnEnd(Robot& robot) override;
	void OnAbilityAttempt() override;
	int AbsorbDamage(int amount) override;
	bool BlocksMovement() const override;
	bool BlocksAbility() const override;
	int AttackBonus() const override;
};

#endif
