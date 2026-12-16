#ifndef ROBOT_LAB_TIMED_STATUS_H_
#define ROBOT_LAB_TIMED_STATUS_H_

#include <string>

#include "neutral_status.h"

class TimedStatus : public NeutralStatus {
public:
	explicit TimedStatus(int turns);

	int Magnitude() const override;
	void Stack(const Status& other) override;
	void OnTurnEnd(Robot& robot) override;
	bool IsExpired() const override;

	int remaining_turns() const;

protected:
	virtual void OnTick(Robot& robot);

	std::string DescribeWithTurns(const std::string& label) const;

private:
	int turns_;
};

#endif
