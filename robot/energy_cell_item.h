#ifndef ROBOT_LAB_ENERGY_CELL_ITEM_H_
#define ROBOT_LAB_ENERGY_CELL_ITEM_H_

#include "item.h"

class EnergyCellItem : public Item {
public:
	ItemKind Kind() const override;
	std::string Describe() const override;
	void Use(Robot& robot) const override;
	std::unique_ptr<Item> Clone() const override;

private:
	static constexpr int kEnergyRestored = 30;
};

#endif
