#include "inventory.h"

int Inventory::size() const {
	return items_.size();
}

bool Inventory::IsEmpty() const {
	return items_.IsEmpty();
}

const Item& Inventory::At(int index) const {
	return items_.At(index);
}

void Inventory::Add(const Item& item) {
	items_.Add(item.Clone());
}

std::unique_ptr<Item> Inventory::Take(int index) {
	return items_.Release(index);
}
