#include "attack_boost_status.h"

#include "status_visitor.h"

#include <stdexcept>

AttackBoostStatus::AttackBoostStatus(int turns, int bonus)
		: TimedStatus(turns), bonus_(bonus) {
	if (bonus <= 0) {
		throw std::invalid_argument("Attack bonus must be positive");
	}
}

StatusKind AttackBoostStatus::Kind() const {
	return StatusKind::kAttackBoost;
}

std::string AttackBoostStatus::Describe() const {
	return DescribeWithTurns("ATK+" + std::to_string(bonus_));
}

std::unique_ptr<Status> AttackBoostStatus::Clone() const {
	return std::make_unique<AttackBoostStatus>(*this);
}

int AttackBoostStatus::AttackBonus() const {
	return IsExpired() ? 0 : bonus_;
}

void AttackBoostStatus::Accept(StatusVisitor& visitor) const {
	visitor.Visit(*this);
}

int AttackBoostStatus::bonus() const {
	return bonus_;
}
