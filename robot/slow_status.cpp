#include "slow_status.h"

#include "status_visitor.h"

SlowStatus::SlowStatus(int turns) : TimedStatus(turns) {
}

StatusKind SlowStatus::Kind() const {
	return StatusKind::kSlow;
}

std::string SlowStatus::Describe() const {
	return DescribeWithTurns("Slow");
}

std::unique_ptr<Status> SlowStatus::Clone() const {
	return std::make_unique<SlowStatus>(*this);
}

bool SlowStatus::BlocksMovement() const {
	return !IsExpired();
}

void SlowStatus::Accept(StatusVisitor& visitor) const {
	visitor.Visit(*this);
}
