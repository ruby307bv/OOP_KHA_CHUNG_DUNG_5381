#ifndef ROBOT_LAB_APPEARANCE_TABLE_H_
#define ROBOT_LAB_APPEARANCE_TABLE_H_

#include <map>
#include <utility>
#include <vector>

#include "entity_appearance.h"
#include "entity_kind.h"
#include "view_mode.h"

class AppearanceTable {
public:
	explicit AppearanceTable(const EntityAppearance& initial);

	const EntityAppearance& Get(ViewMode mode, EntityKind kind) const;

	void Set(ViewMode mode, EntityKind kind, const EntityAppearance& appearance);

	void SetForAllModes(EntityKind kind, const EntityAppearance& appearance);

	std::vector<ViewMode> AllModes() const;
	std::vector<EntityKind> AllKinds() const;

private:
	std::map<std::pair<ViewMode, EntityKind>, EntityAppearance> appearances_;
};

#endif
