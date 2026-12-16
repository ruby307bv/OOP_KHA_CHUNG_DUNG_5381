#include "item_pickup_status.h"

#include "status_visitor.h"

#include "robot.h"

ItemPickupStatus::ItemPickupStatus(const Item& item) : item_(item.Clone()) {
}

ItemPickupStatus::ItemPickupStatus(const ItemPickupStatus& other)
		: NeutralStatus(other), item_(other.item_->Clone()) {
}

StatusKind ItemPickupStatus::Kind() const {
	return StatusKind::kItemPickup;
}

std::string ItemPickupStatus::Describe() const {
	return "Item: " + item_->Describe();
}

std::unique_ptr<Status> ItemPickupStatus::Clone() const {
	return std::make_unique<ItemPickupStatus>(*this);
}

int ItemPickupStatus::Magnitude() const {
	return 1;
}

void ItemPickupStatus::OnApplied(Robot& robot) {
	robot.PickUpItem(*item_);
}

bool ItemPickupStatus::IsExpired() const {
	return true;
}

void ItemPickupStatus::Accept(StatusVisitor& visitor) const {
	visitor.Visit(*this);
}

const Item& ItemPickupStatus::item() const {
	return *item_;
}
