#ifndef ROBOT_LAB_ITEM_CATALOG_H_
#define ROBOT_LAB_ITEM_CATALOG_H_

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "item.h"
#include "item_kind.h"

class ItemCatalog {
public:
	std::vector<ItemKind> AllKinds() const;

	std::unique_ptr<Item> Create(ItemKind kind) const;

	std::string NameOf(ItemKind kind) const;

	std::optional<ItemKind> KindNamed(const std::string& name) const;
};

#endif
