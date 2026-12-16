#ifndef ROBOT_LAB_INVENTORY_H_
#define ROBOT_LAB_INVENTORY_H_

#include <memory>

#include "item.h"
#include "polymorphic_vector.h"

class Inventory {
public:
	int size() const;
	bool IsEmpty() const;
	const Item& At(int index) const;

	void Add(const Item& item);

	std::unique_ptr<Item> Take(int index);

private:
	PolymorphicVector<Item> items_;
};

#endif
