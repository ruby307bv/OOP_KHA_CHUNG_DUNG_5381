#include "level_codec.h"

#include <iomanip>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include "cell.h"
#include "difficulty.h"
#include "game_field.h"
#include "level.h"
#include "position.h"
#include "robot.h"
#include "robot_factory.h"
#include "status_kind.h"
#include "token_reader.h"
#include "visibility_system.h"

void LevelCodec::Write(const Level& level, std::ostream& stream) const {
	const std::optional<int> limit = level.turn_limit();
	stream << "turn " << level.turn_number() << " limit "
			<< (limit.has_value() ? 1 : 0) << ' ' << limit.value_or(0)
			<< " abilities_used " << level.abilities_used_this_turn() << '\n';
	stream << "random " << std::quoted(level.RandomState()) << '\n';
	WriteField(level, stream);

	const std::optional<Position> position = level.field().FindRobot(level.player());
	if (!position.has_value()) {
		throw std::logic_error("The player is not on the field");
	}
	stream << "player " << position->column() << ' ' << position->row() << ' ';
	robot_codec_.Write(level.player(), stream);
	stream << "enemies ";
	WriteRobots(level, level.LivingEnemies(), stream);
	stream << "allies ";
	WriteRobots(level, level.LivingAllies(), stream);
	WriteFactories(level, stream);
	stream << "end_level\n";
}

std::unique_ptr<Level> LevelCodec::Read(TokenReader& reader,
		const Difficulty& difficulty) const {
	reader.Expect("turn");
	const int turn = reader.ReadInt(1, kMaxTurns);
	reader.Expect("limit");
	const bool has_limit = reader.ReadFlag();
	const int limit = reader.ReadInt(0, kMaxTurns);
	reader.Expect("abilities_used");
	const int abilities_used = reader.ReadInt(0, kMaxTurns);
	reader.Expect("random");
	const std::string random_state = reader.ReadQuoted();

	GameField field = ReadField(reader);
	const int width = field.width();
	const std::vector<bool> discovered =
			ReadDiscovered(reader, width * field.height());

	reader.Expect("player");
	const int column = reader.ReadInt(0, width - 1);
	const int row = reader.ReadInt(0, field.height() - 1);
	const Robot player = robot_codec_.Read(reader);

	auto level = std::make_unique<Level>(std::move(field), player,
			Position(column, row), 0, difficulty);
	reader.Expect("enemies");
	ReadRobots(reader, *level, true);
	reader.Expect("allies");
	ReadRobots(reader, *level, false);
	ReadFactories(reader, *level);
	reader.Expect("end_level");

	if (has_limit) {
		level->SetTurnLimit(limit);
	}
	level->RestoreProgress(turn, abilities_used, random_state);
	for (int index = 0; index < static_cast<int>(discovered.size()); ++index) {
		if (discovered[index]) {
			level->MarkDiscovered(index % width, index / width);
		}
	}
	return level;
}

void LevelCodec::WriteField(const Level& level, std::ostream& stream) const {
	const GameField& field = level.field();
	stream << "field " << field.width() << ' ' << field.height() << '\n';
	for (int row = 0; row < field.height(); ++row) {
		for (int column = 0; column < field.width(); ++column) {
			const Cell& cell = field.CellAt(column, row);
			const bool wall = !cell.IsPassable() && !cell.HasFactory();
			stream << (wall ? 1 : 0) << ' ' << cell.traversal_difficulty() << ' ';
			status_codec_.WriteCellStatuses(cell.statuses(), stream);
			stream << '\n';
		}
	}
	stream << "discovered ";
	for (int row = 0; row < field.height(); ++row) {
		for (int column = 0; column < field.width(); ++column) {
			stream << (level.visibility().IsDiscovered(column, row) ? '1' : '0');
		}
	}
	stream << '\n';
}

void LevelCodec::WriteRobots(const Level& level,
		const std::vector<const Robot*>& robots, std::ostream& stream) const {
	stream << robots.size() << '\n';
	for (const Robot* robot : robots) {
		const std::optional<Position> position = level.field().FindRobot(*robot);
		if (!position.has_value()) {
			throw std::logic_error("A living robot is not on the field");
		}
		stream << position->column() << ' ' << position->row() << ' ';
		robot_codec_.Write(*robot, stream);
	}
}

void LevelCodec::WriteFactories(const Level& level,
		std::ostream& stream) const {
	const std::vector<RobotFactory>& factories = level.factories();
	stream << "factories " << factories.size() << '\n';
	for (const RobotFactory& factory : factories) {
		stream << factory.top_left().column() << ' ' << factory.top_left().row()
				<< ' ' << factory.spawn_interval() << ' '
				<< factory.turns_since_spawn() << ' ';
		robot_codec_.Write(factory.blueprint(), stream);
	}
}

GameField LevelCodec::ReadField(TokenReader& reader) const {
	reader.Expect("field");
	const int width = reader.ReadInt(GameField::kMinSize, Level::kMaxWidth);
	const int height = reader.ReadInt(GameField::kMinSize, Level::kMaxHeight);
	GameField field(width, height);
	for (int row = 0; row < height; ++row) {
		for (int column = 0; column < width; ++column) {
			const bool wall = reader.ReadFlag();
			field.SetTraversalDifficulty(column, row,
					reader.ReadInt(Cell::kMinTraversalDifficulty,
							Cell::kMaxTraversalDifficulty));
			if (wall) {
				field.SetPassable(column, row, false);
			}
			const int status_count = reader.ReadInt(0, 2);
			for (int index = 0; index < status_count; ++index) {
				const std::unique_ptr<Status> status = status_codec_.Read(reader);
				if (status->Kind() == StatusKind::kAttackBoost) {
					throw std::runtime_error("this status cannot lie on a cell");
				}
				field.AddCellStatus(column, row, *status);
			}
		}
	}
	return field;
}

std::vector<bool> LevelCodec::ReadDiscovered(TokenReader& reader,
		int cell_count) const {
	reader.Expect("discovered");
	const std::string marks = reader.ReadWord();
	if (static_cast<int>(marks.size()) != cell_count) {
		throw std::runtime_error("discovered map has a wrong size");
	}
	std::vector<bool> discovered;
	for (char mark : marks) {
		if (mark != '0' && mark != '1') {
			throw std::runtime_error("discovered map has a wrong symbol");
		}
		discovered.push_back(mark == '1');
	}
	return discovered;
}

void LevelCodec::ReadRobots(TokenReader& reader, Level& level,
		bool enemies) const {
	const int count = reader.ReadInt(0, kMaxRobots);
	const GameField& field = level.field();
	for (int index = 0; index < count; ++index) {
		const int column = reader.ReadInt(0, field.width() - 1);
		const int row = reader.ReadInt(0, field.height() - 1);
		const Robot robot = robot_codec_.Read(reader);
		if (enemies) {
			if (robot.abilities().IsEmpty()) {
				throw std::runtime_error("a saved enemy has no abilities");
			}
			level.AddEnemy(robot, Position(column, row));
		} else {
			level.AddAlly(robot, Position(column, row));
		}
	}
}

void LevelCodec::ReadFactories(TokenReader& reader, Level& level) const {
	reader.Expect("factories");
	const int count = reader.ReadInt(0, kMaxRobots);
	const GameField& field = level.field();
	for (int index = 0; index < count; ++index) {
		const int column = reader.ReadInt(0, field.width() - 1);
		const int row = reader.ReadInt(0, field.height() - 1);
		const int interval = reader.ReadInt(1, kMaxTurns);
		const int progress = reader.ReadInt(0, interval);
		RobotFactory factory(Position(column, row), interval,
				robot_codec_.Read(reader));
		factory.RestoreProgress(progress);
		level.AddFactory(factory);
	}
}
