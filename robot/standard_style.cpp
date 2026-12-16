#include "standard_style.h"

#include "entity_appearance.h"
#include "rgb_color.h"

StandardStyle::StandardStyle() : table_(CreateTable()) {
}

const AppearanceTable& StandardStyle::table() const {
	return table_;
}

const std::optional<std::string>& StandardStyle::warning() const {
	return warning_;
}

AppearanceTable StandardStyle::CreateTable() const {
	const RgbColor black(0, 0, 0);
	const RgbColor light(230, 230, 230);
	AppearanceTable table(EntityAppearance("", light));
	table.SetForAllModes(EntityKind::kPlayer, EntityAppearance("@", black));
	table.SetForAllModes(EntityKind::kAlly, EntityAppearance("A", black));
	table.SetForAllModes(EntityKind::kEnemy, EntityAppearance("E", black));
	table.SetForAllModes(EntityKind::kFactory, EntityAppearance("F", light));
	table.SetForAllModes(EntityKind::kWall, EntityAppearance("#", light));
	table.SetForAllModes(EntityKind::kSlowTerrain,
			EntityAppearance(std::string(1, EntityAppearance::kNumberPlaceholder),
					light));
	table.SetForAllModes(EntityKind::kPlainTerrain, EntityAppearance("", light));
	table.SetForAllModes(EntityKind::kHidden,
			EntityAppearance("?", RgbColor(90, 90, 100)));
	table.SetForAllModes(EntityKind::kStatusCell, EntityAppearance("", light));

	table.Set(ViewMode::kEnemies, EntityKind::kEnemy,
			EntityAppearance("E", RgbColor(255, 255, 255)));
	table.Set(ViewMode::kImpassable, EntityKind::kWall,
			EntityAppearance("X", RgbColor(255, 210, 0)));
	table.Set(ViewMode::kStatusCells, EntityKind::kStatusCell,
			EntityAppearance("*", RgbColor(255, 80, 255)));
	return table;
}
