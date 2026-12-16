#ifndef ROBOT_LAB_STATUS_LIST_H_
#define ROBOT_LAB_STATUS_LIST_H_

#include <memory>

#include "polymorphic_vector.h"
#include "status.h"

class Robot;

class StatusList {
public:
	int size() const;
	bool IsEmpty() const;
	const Status& At(int index) const;

	void Add(std::unique_ptr<Status> status);
	void RemoveAt(int index);
	void RemoveExpired();

	void ProcessTurnEnd(Robot& robot);

	int AbsorbDamage(int amount);

	bool BlocksMovement() const;

	bool ConsumeAbilityBlock();

	int AttackBonus() const;

private:
	PolymorphicVector<Status> statuses_;
};

#endif
