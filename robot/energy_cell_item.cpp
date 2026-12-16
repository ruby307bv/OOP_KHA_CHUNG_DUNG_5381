#include "energy_cell_item.h"

#include "robot.h"

ItemKind EnergyCellItem::Kind() const {
	return ItemKind::kEnergyCell;
}

std::string EnergyCellItem::Describe() const {
	return "Energy cell (+" + std::to_string(kEnergyRestored) + " EN)";
}

void EnergyCellItem::Use(Robot& robot) const {
	robot.RestoreEnergy(kEnergyRestored);
}

std::unique_ptr<Item> EnergyCellItem::Clone() const {
	return std::make_unique<EnergyCellItem>(*this);
}
