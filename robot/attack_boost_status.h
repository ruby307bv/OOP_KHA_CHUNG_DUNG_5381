#ifndef ROBOT_LAB_ATTACK_BOOST_STATUS_H_
#define ROBOT_LAB_ATTACK_BOOST_STATUS_H_

#include "timed_status.h"

class AttackBoostStatus : public TimedStatus {
public:
	AttackBoostStatus(int turns, int bonus);

	StatusKind Kind() const override;
	std::string Describe() const override;
	std::unique_ptr<Status> Clone() const override;
	void Accept(StatusVisitor& visitor) const override;
	int AttackBonus() const override;
	int bonus() const;

private:
	int bonus_;
};

#endif
