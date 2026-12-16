#ifndef ROBOT_LAB_BURN_STATUS_H_
#define ROBOT_LAB_BURN_STATUS_H_

#include "timed_status.h"

class BurnStatus : public TimedStatus {
public:
	BurnStatus(int turns, int damage_per_turn);

	StatusKind Kind() const override;
	std::string Describe() const override;
	std::unique_ptr<Status> Clone() const override;
	int damage_per_turn() const;
	void Accept(StatusVisitor& visitor) const override;

protected:
	void OnTick(Robot& robot) override;

private:
	int damage_per_turn_;
};

#endif
