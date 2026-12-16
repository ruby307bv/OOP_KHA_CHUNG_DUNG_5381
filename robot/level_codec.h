#ifndef ROBOT_LAB_LEVEL_CODEC_H_
#define ROBOT_LAB_LEVEL_CODEC_H_

#include <memory>
#include <ostream>
#include <vector>

#include "robot_codec.h"
#include "status_codec.h"

class Difficulty;
class GameField;
class Level;
class Robot;
class TokenReader;

class LevelCodec {
public:
	void Write(const Level& level, std::ostream& stream) const;

	std::unique_ptr<Level> Read(TokenReader& reader,
			const Difficulty& difficulty) const;

private:
	static constexpr int kMaxTurns = 100000;
	static constexpr int kMaxRobots = 1000;

	void WriteField(const Level& level, std::ostream& stream) const;
	void WriteRobots(const Level& level, const std::vector<const Robot*>& robots,
			std::ostream& stream) const;
	void WriteFactories(const Level& level, std::ostream& stream) const;

	GameField ReadField(TokenReader& reader) const;
	std::vector<bool> ReadDiscovered(TokenReader& reader, int cell_count) const;
	void ReadRobots(TokenReader& reader, Level& level, bool enemies) const;
	void ReadFactories(TokenReader& reader, Level& level) const;

	RobotCodec robot_codec_;
	StatusCodec status_codec_;
};

#endif
