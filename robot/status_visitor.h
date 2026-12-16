#ifndef ROBOT_LAB_STATUS_VISITOR_H_
#define ROBOT_LAB_STATUS_VISITOR_H_

class AttackBoostStatus;
class BurnStatus;
class ItemPickupStatus;
class OverloadStatus;
class ShieldStatus;
class SlowStatus;

class StatusVisitor {
public:
	virtual ~StatusVisitor() = 0;

	virtual void Visit(const SlowStatus& status) = 0;
	virtual void Visit(const OverloadStatus& status) = 0;
	virtual void Visit(const BurnStatus& status) = 0;
	virtual void Visit(const ShieldStatus& status) = 0;
	virtual void Visit(const AttackBoostStatus& status) = 0;
	virtual void Visit(const ItemPickupStatus& status) = 0;
};

inline StatusVisitor::~StatusVisitor() = default;

#endif
