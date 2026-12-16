#include "bounded_value.h"

#include <algorithm>
#include <stdexcept>

BoundedValue::BoundedValue(int maximum) : current_(maximum), maximum_(maximum) {
	ValidateMaximum(maximum);
}

int BoundedValue::current() const {
	return current_;
}

int BoundedValue::maximum() const {
	return maximum_;
}

bool BoundedValue::IsEmpty() const {
	return current_ == 0;
}

bool BoundedValue::IsFull() const {
	return current_ == maximum_;
}

int BoundedValue::Increase(int amount) {
	ValidateAmount(amount);
	const int added = std::min(amount, maximum_ - current_);
	current_ += added;
	return added;
}

int BoundedValue::Decrease(int amount) {
	ValidateAmount(amount);
	const int removed = std::min(amount, current_);
	current_ -= removed;
	return removed;
}

void BoundedValue::Fill() {
	current_ = maximum_;
}

void BoundedValue::SetMaximum(int maximum) {
	ValidateMaximum(maximum);
	maximum_ = maximum;
	current_ = std::min(current_, maximum_);
}

void BoundedValue::ValidateAmount(int amount) const {
	if (amount < 0) {
		throw std::invalid_argument("Amount must not be negative");
	}
}

void BoundedValue::ValidateMaximum(int maximum) const {
	if (maximum <= 0) {
		throw std::invalid_argument("Maximum must be positive");
	}
}
