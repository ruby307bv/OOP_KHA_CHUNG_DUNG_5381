#include "attack_booster_item.h"

#include "attack_boost_status.h"
#include "robot.h"

ItemKind AttackBoosterItem::Kind() const {
	return ItemKind::kAttackBooster;
}

std::string AttackBoosterItem::Describe() const {
	return "Attack booster (+" + std::to_string(kAttackBonus) + " ATK for " +
			std::to_string(kDurationTurns) + " turns)";
}

void AttackBoosterItem::Use(Robot& robot) const {
	robot.ApplyStatus(AttackBoostStatus(kDurationTurns, kAttackBonus));
}

std::unique_ptr<Item> AttackBoosterItem::Clone() const {
	return std::make_unique<AttackBoosterItem>(*this);
}
