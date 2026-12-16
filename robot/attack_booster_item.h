#ifndef ROBOT_LAB_ATTACK_BOOSTER_ITEM_H_
#define ROBOT_LAB_ATTACK_BOOSTER_ITEM_H_

#include "item.h"

class AttackBoosterItem : public Item {
public:
	ItemKind Kind() const override;
	std::string Describe() const override;
	void Use(Robot& robot) const override;
	std::unique_ptr<Item> Clone() const override;

private:
	static constexpr int kAttackBonus = 10;
	static constexpr int kDurationTurns = 3;
};

#endif
