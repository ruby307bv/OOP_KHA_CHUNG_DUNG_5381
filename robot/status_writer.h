#ifndef ROBOT_LAB_STATUS_WRITER_H_
#define ROBOT_LAB_STATUS_WRITER_H_

#include <ostream>

#include "item_catalog.h"
#include "status_visitor.h"

class StatusWriter : public StatusVisitor {
public:
	explicit StatusWriter(std::ostream& stream);

	void Visit(const SlowStatus& status) override;
	void Visit(const OverloadStatus& status) override;
	void Visit(const BurnStatus& status) override;
	void Visit(const ShieldStatus& status) override;
	void Visit(const AttackBoostStatus& status) override;
	void Visit(const ItemPickupStatus& status) override;

private:
	std::ostream& stream_;
	ItemCatalog item_catalog_;
};

#endif
