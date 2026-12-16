#include "timed_status.h"

#include <stdexcept>

TimedStatus::TimedStatus(int turns) : turns_(turns) {
	if (turns <= 0) {
		throw std::invalid_argument("Status duration must be positive");
	}
}

int TimedStatus::Magnitude() const {
	return turns_;
}

void TimedStatus::Stack(const Status& other) {
	turns_ += other.Magnitude();
}

void TimedStatus::OnTurnEnd(Robot& robot) {
	if (IsExpired()) {
		return;
	}
	OnTick(robot);
	--turns_;
}

bool TimedStatus::IsExpired() const {
	return turns_ == 0;
}

int TimedStatus::remaining_turns() const {
	return turns_;
}

void TimedStatus::OnTick(Robot&) {
}

std::string TimedStatus::DescribeWithTurns(const std::string& label) const {
	return label + "(" + std::to_string(turns_) + ")";
}
