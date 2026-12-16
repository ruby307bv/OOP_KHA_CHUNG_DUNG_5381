#ifndef ROBOT_LAB_ITEM_PICKUP_STATUS_H_
#define ROBOT_LAB_ITEM_PICKUP_STATUS_H_

#include <memory>

#include "item.h"
#include "neutral_status.h"

class ItemPickupStatus : public NeutralStatus {
public:
	explicit ItemPickupStatus(const Item& item);
	ItemPickupStatus(const ItemPickupStatus& other);
	ItemPickupStatus& operator=(const ItemPickupStatus&) = delete;

	StatusKind Kind() const override;
	std::string Describe() const override;
	std::unique_ptr<Status> Clone() const override;
	void Accept(StatusVisitor& visitor) const override;
	int Magnitude() const override;
	void OnApplied(Robot& robot) override;
	bool IsExpired() const override;

	const Item& item() const;

private:
	std::unique_ptr<Item> item_;
};

#endif
