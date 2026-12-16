#include "repair_kit_item.h"

#include "robot.h"

ItemKind RepairKitItem::Kind() const {
	return ItemKind::kRepairKit;
}

std::string RepairKitItem::Describe() const {
	return "Repair kit (+" + std::to_string(kHealthRestored) + " HP)";
}

void RepairKitItem::Use(Robot& robot) const {
	robot.RestoreHealth(kHealthRestored);
}

std::unique_ptr<Item> RepairKitItem::Clone() const {
	return std::make_unique<RepairKitItem>(*this);
}
