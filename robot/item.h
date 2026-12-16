#ifndef ROBOT_LAB_ITEM_H_
#define ROBOT_LAB_ITEM_H_

#include <memory>
#include <string>

#include "item_kind.h"

class Robot;

class Item {
public:
	virtual ~Item() = 0;

	virtual ItemKind Kind() const = 0;

	virtual std::string Describe() const = 0;

	virtual void Use(Robot& robot) const = 0;

	virtual std::unique_ptr<Item> Clone() const = 0;
};

inline Item::~Item() = default;

#endif
