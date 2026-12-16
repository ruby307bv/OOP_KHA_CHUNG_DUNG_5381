#include "experience.h"

#include <algorithm>
#include <stdexcept>

namespace {
constexpr int kPercentBase = 100;
}

Experience::Experience(int required_for_next_rank, int growth_percent)
		: current_(0),
			required_for_next_rank_(required_for_next_rank),
			growth_percent_(growth_percent) {
	if (required_for_next_rank <= 0) {
		throw std::invalid_argument("Required experience must be positive");
	}
	if (growth_percent <= kPercentBase) {
		throw std::invalid_argument("Growth percent must be greater than 100");
	}
}

int Experience::current() const {
	return current_;
}

int Experience::required_for_next_rank() const {
	return required_for_next_rank_;
}

int Experience::Add(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Experience amount must not be negative");
	}
	current_ += amount;
	int ranks_gained = 0;
	while (current_ >= required_for_next_rank_) {
		current_ -= required_for_next_rank_;
		const int scaled = required_for_next_rank_ * growth_percent_ / kPercentBase;
		required_for_next_rank_ = std::max(scaled, required_for_next_rank_ + 1);
		++ranks_gained;
	}
	return ranks_gained;
}

void Experience::Restore(int current, int required_for_next_rank) {
	if (required_for_next_rank <= 0 || current < 0 ||
			current >= required_for_next_rank) {
		throw std::invalid_argument("Saved experience is invalid");
	}
	current_ = current;
	required_for_next_rank_ = required_for_next_rank;
}
