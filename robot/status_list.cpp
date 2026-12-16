#include "status_list.h"

#include <stdexcept>
#include <utility>

int StatusList::size() const {
	return statuses_.size();
}

bool StatusList::IsEmpty() const {
	return statuses_.IsEmpty();
}

const Status& StatusList::At(int index) const {
	return statuses_.At(index);
}

void StatusList::Add(std::unique_ptr<Status> status) {
	if (status == nullptr) {
		throw std::invalid_argument("Status must not be null");
	}
	for (int index = 0; index < statuses_.size(); ++index) {
		Status& existing = statuses_.At(index);
		if (existing.Kind() == status->Kind() && !existing.IsExpired()) {
			existing.Stack(*status);
			return;
		}
	}
	statuses_.Add(std::move(status));
}

void StatusList::RemoveAt(int index) {
	statuses_.RemoveAt(index);
}

void StatusList::RemoveExpired() {
	statuses_.RemoveIf([](const Status& status) { return status.IsExpired(); });
}

void StatusList::ProcessTurnEnd(Robot& robot) {
	for (int index = 0; index < statuses_.size(); ++index) {
		statuses_.At(index).OnTurnEnd(robot);
	}
	RemoveExpired();
}

int StatusList::AbsorbDamage(int amount) {
	int remaining = amount;
	for (int index = 0; index < statuses_.size() && remaining > 0; ++index) {
		remaining = statuses_.At(index).AbsorbDamage(remaining);
	}
	return remaining;
}

bool StatusList::BlocksMovement() const {
	for (int index = 0; index < statuses_.size(); ++index) {
		if (statuses_.At(index).BlocksMovement()) {
			return true;
		}
	}
	return false;
}

bool StatusList::ConsumeAbilityBlock() {
	bool blocked = false;
	for (int index = 0; index < statuses_.size(); ++index) {
		Status& status = statuses_.At(index);
		blocked = blocked || status.BlocksAbility();
		status.OnAbilityAttempt();
	}
	RemoveExpired();
	return blocked;
}

int StatusList::AttackBonus() const {
	int bonus = 0;
	for (int index = 0; index < statuses_.size(); ++index) {
		bonus += statuses_.At(index).AttackBonus();
	}
	return bonus;
}
