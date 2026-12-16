#include "appearance_table.h"

AppearanceTable::AppearanceTable(const EntityAppearance& initial) {
	for (ViewMode mode : AllModes()) {
		for (EntityKind kind : AllKinds()) {
			appearances_.emplace(std::make_pair(mode, kind), initial);
		}
	}
}

const EntityAppearance& AppearanceTable::Get(ViewMode mode,
		EntityKind kind) const {
	return appearances_.at(std::make_pair(mode, kind));
}

void AppearanceTable::Set(ViewMode mode, EntityKind kind,
		const EntityAppearance& appearance) {
	appearances_.at(std::make_pair(mode, kind)) = appearance;
}

void AppearanceTable::SetForAllModes(EntityKind kind,
		const EntityAppearance& appearance) {
	for (ViewMode mode : AllModes()) {
		Set(mode, kind, appearance);
	}
}

std::vector<ViewMode> AppearanceTable::AllModes() const {
	return {ViewMode::kStandard, ViewMode::kEnemies, ViewMode::kImpassable,
			ViewMode::kStatusCells};
}

std::vector<EntityKind> AppearanceTable::AllKinds() const {
	return {EntityKind::kPlayer, EntityKind::kAlly, EntityKind::kEnemy,
			EntityKind::kFactory, EntityKind::kWall, EntityKind::kSlowTerrain,
			EntityKind::kPlainTerrain, EntityKind::kStatusCell, EntityKind::kHidden};
}
