#include "neutral_status.h"

void NeutralStatus::Stack(const Status&) {
}

void NeutralStatus::OnApplied(Robot&) {
}

void NeutralStatus::OnTurnEnd(Robot&) {
}

void NeutralStatus::OnAbilityAttempt() {
}

int NeutralStatus::AbsorbDamage(int amount) {
	return amount;
}

bool NeutralStatus::BlocksMovement() const {
	return false;
}

bool NeutralStatus::BlocksAbility() const {
	return false;
}

int NeutralStatus::AttackBonus() const {
	return 0;
}
