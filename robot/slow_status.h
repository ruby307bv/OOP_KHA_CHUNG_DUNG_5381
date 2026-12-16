#ifndef ROBOT_LAB_SLOW_STATUS_H_
#define ROBOT_LAB_SLOW_STATUS_H_

#include "timed_status.h"

class SlowStatus : public TimedStatus {
public:
	explicit SlowStatus(int turns);

	StatusKind Kind() const override;
	std::string Describe() const override;
	std::unique_ptr<Status> Clone() const override;
	void Accept(StatusVisitor& visitor) const override;
	bool BlocksMovement() const override;
};

#endif
