#ifndef ROBOT_LAB_ROBOT_CODEC_H_
#define ROBOT_LAB_ROBOT_CODEC_H_

#include <ostream>

#include "ability_catalog.h"
#include "item_catalog.h"
#include "status_codec.h"

class Robot;
class TokenReader;

class RobotCodec {
public:
	void Write(const Robot& robot, std::ostream& stream) const;

	Robot Read(TokenReader& reader) const;

private:
	static constexpr int kMaxValue = 100000;
	static constexpr int kMaxUpgrades = 100;
	static constexpr int kMaxListSize = 100;

	void WriteAbilities(const Robot& robot, std::ostream& stream) const;
	void WriteInventory(const Robot& robot, std::ostream& stream) const;
	void ReadAbilities(TokenReader& reader, Robot& robot) const;
	void ReadStatuses(TokenReader& reader, Robot& robot) const;
	void ReadInventory(TokenReader& reader, Robot& robot) const;

	AbilityCatalog ability_catalog_;
	ItemCatalog item_catalog_;
	StatusCodec status_codec_;
};

#endif
