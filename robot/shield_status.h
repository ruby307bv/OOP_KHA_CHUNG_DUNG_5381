#ifndef ROBOT_LAB_SHIELD_STATUS_H_
#define ROBOT_LAB_SHIELD_STATUS_H_

#include "neutral_status.h"

class ShieldStatus : public NeutralStatus {
public:
	explicit ShieldStatus(int amount);

	StatusKind Kind() const override;
	std::string Describe() const override;
	std::unique_ptr<Status> Clone() const override;
	void Accept(StatusVisitor& visitor) const override;
	int Magnitude() const override;
	void Stack(const Status& other) override;
	int AbsorbDamage(int amount) override;
	bool IsExpired() const override;

private:
	int amount_;
};

#endif
