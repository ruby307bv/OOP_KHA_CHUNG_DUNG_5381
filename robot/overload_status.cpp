#include "overload_status.h"

#include "status_visitor.h"

OverloadStatus::OverloadStatus() : active_(true) {
}

StatusKind OverloadStatus::Kind() const {
	return StatusKind::kOverload;
}

std::string OverloadStatus::Describe() const {
	return "Overload";
}

std::unique_ptr<Status> OverloadStatus::Clone() const {
	return std::make_unique<OverloadStatus>(*this);
}

int OverloadStatus::Magnitude() const {
	return active_ ? 1 : 0;
}

void OverloadStatus::OnAbilityAttempt() {
	active_ = false;
}

bool OverloadStatus::BlocksAbility() const {
	return active_;
}

bool OverloadStatus::IsExpired() const {
	return !active_;
}

void OverloadStatus::Accept(StatusVisitor& visitor) const {
	visitor.Visit(*this);
}
