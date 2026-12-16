#ifndef ROBOT_LAB_STATUS_H_
#define ROBOT_LAB_STATUS_H_

#include <memory>
#include <string>

#include "status_kind.h"

class Robot;
class StatusVisitor;

class Status {
public:
	virtual ~Status() = 0;

	virtual StatusKind Kind() const = 0;

	virtual std::string Describe() const = 0;

	virtual std::unique_ptr<Status> Clone() const = 0;

	virtual int Magnitude() const = 0;

	virtual void Stack(const Status& other) = 0;

	virtual void OnApplied(Robot& robot) = 0;

	virtual void OnTurnEnd(Robot& robot) = 0;

	virtual void OnAbilityAttempt() = 0;

	virtual int AbsorbDamage(int amount) = 0;

	virtual bool BlocksMovement() const = 0;
	virtual bool BlocksAbility() const = 0;
	virtual int AttackBonus() const = 0;

	virtual bool IsExpired() const = 0;

	virtual void Accept(StatusVisitor& visitor) const = 0;
};

inline Status::~Status() = default;

#endif
