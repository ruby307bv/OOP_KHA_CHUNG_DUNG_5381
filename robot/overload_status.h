#ifndef ROBOT_LAB_OVERLOAD_STATUS_H_
#define ROBOT_LAB_OVERLOAD_STATUS_H_

#include "neutral_status.h"

class OverloadStatus : public NeutralStatus {
public:
	OverloadStatus();

	StatusKind Kind() const override;
	std::string Describe() const override;
	std::unique_ptr<Status> Clone() const override;
	void Accept(StatusVisitor& visitor) const override;
	int Magnitude() const override;
	void OnAbilityAttempt() override;
	bool BlocksAbility() const override;
	bool IsExpired() const override;

private:
	bool active_;
};

#endif
