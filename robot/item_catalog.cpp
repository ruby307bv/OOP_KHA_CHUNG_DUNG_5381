#include "item_catalog.h"

#include "attack_booster_item.h"
#include "energy_cell_item.h"
#include "repair_kit_item.h"

std::vector<ItemKind> ItemCatalog::AllKinds() const {
	return {ItemKind::kRepairKit, ItemKind::kEnergyCell, ItemKind::kAttackBooster};
}

std::unique_ptr<Item> ItemCatalog::Create(ItemKind kind) const {
	switch (kind) {
		case ItemKind::kRepairKit:
			return std::make_unique<RepairKitItem>();
		case ItemKind::kEnergyCell:
			return std::make_unique<EnergyCellItem>();
		case ItemKind::kAttackBooster:
			return std::make_unique<AttackBoosterItem>();
	}
	return std::make_unique<RepairKitItem>();
}

std::string ItemCatalog::NameOf(ItemKind kind) const {
	switch (kind) {
		case ItemKind::kRepairKit:
			return "repair_kit";
		case ItemKind::kEnergyCell:
			return "energy_cell";
		case ItemKind::kAttackBooster:
			return "attack_booster";
	}
	return "";
}

std::optional<ItemKind> ItemCatalog::KindNamed(const std::string& name) const {
	for (ItemKind kind : AllKinds()) {
		if (NameOf(kind) == name) {
			return kind;
		}
	}
	return std::nullopt;
}
