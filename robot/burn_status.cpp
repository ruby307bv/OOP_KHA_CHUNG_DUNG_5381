#include "burn_status.h"

#include "status_visitor.h"

#include <stdexcept>

#include "robot.h"

BurnStatus::BurnStatus(int turns, int damage_per_turn)
		: TimedStatus(turns), damage_per_turn_(damage_per_turn) {
	if (damage_per_turn <= 0) {
		throw std::invalid_argument("Burn damage must be positive");
	}
}

StatusKind BurnStatus::Kind() const {
	return StatusKind::kBurn;
}

std::string BurnStatus::Describe() const {
	return DescribeWithTurns("Burn");
}

std::unique_ptr<Status> BurnStatus::Clone() const {
	return std::make_unique<BurnStatus>(*this);
}

void BurnStatus::OnTick(Robot& robot) {
	robot.TakeDamage(damage_per_turn_);
}

void BurnStatus::Accept(StatusVisitor& visitor) const {
	visitor.Visit(*this);
}

int BurnStatus::damage_per_turn() const {
	return damage_per_turn_;
}
