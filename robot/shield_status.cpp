#include "shield_status.h"

#include "status_visitor.h"

#include <stdexcept>

ShieldStatus::ShieldStatus(int amount) : amount_(amount) {
	if (amount <= 0) {
		throw std::invalid_argument("Shield amount must be positive");
	}
}

StatusKind ShieldStatus::Kind() const {
	return StatusKind::kShield;
}

std::string ShieldStatus::Describe() const {
	return "Shield(" + std::to_string(amount_) + ")";
}

std::unique_ptr<Status> ShieldStatus::Clone() const {
	return std::make_unique<ShieldStatus>(*this);
}

int ShieldStatus::Magnitude() const {
	return amount_;
}

void ShieldStatus::Stack(const Status& other) {
	amount_ += other.Magnitude();
}

int ShieldStatus::AbsorbDamage(int amount) {
	if (amount > amount_) {
		const int passed = amount - amount_;
		amount_ = 0;
		return passed;
	}
	amount_ -= amount;
	return 0;
}

bool ShieldStatus::IsExpired() const {
	return amount_ == 0;
}

void ShieldStatus::Accept(StatusVisitor& visitor) const {
	visitor.Visit(*this);
}
