#include "info_panel_painter.h"

#include <optional>

#include "ability.h"
#include "ability_set.h"
#include "appearance_table.h"
#include "cell.h"
#include "difficulty.h"
#include "game_session.h"
#include "game_settings.h"
#include "level.h"
#include "game_field.h"
#include "game_state.h"
#include "inventory.h"
#include "item.h"
#include "player_action_controller.h"
#include "position.h"
#include "robot.h"
#include "screen_layout.h"
#include "status.h"
#include "status_list.h"
#include "text_brush.h"
#include "visibility_system.h"

InfoPanelPainter::InfoPanelPainter(const TextBrush& brush,
		const ScreenLayout& layout, const AppearanceTable& appearances)
		: brush_(brush), layout_(layout), appearances_(appearances) {
}

void InfoPanelPainter::Draw(const GameSession& session, ViewMode mode,
		const std::string& view_mode_name, const std::string& notice,
		const std::string& keys_hint) const {
	const Level& game = session.level();
	const PlayerActionController& controller = session.controller();
	const sf::Vector2f origin = layout_.PanelOrigin();
	const float half_width = layout_.WindowWidth() / 2.0f;
	const float header_height = brush_.LineHeight(kHeaderSize) + 4.0f;
	brush_.Draw(HeaderLine(session, view_mode_name), origin,
			sf::Color(255, 230, 120), kHeaderSize);

	const sf::Vector2f body(origin.x, origin.y + header_height);
	DrawLines(PlayerLines(game, controller, mode), body, sf::Color::White);
	brush_.Draw(DifficultyLine(session), {half_width, body.y},
			sf::Color(255, 150, 150), kTextSize);
	DrawLines(VisibleRobotLines(game, mode),
			{half_width, body.y + brush_.LineHeight(kTextSize)},
			sf::Color(210, 210, 210));

	const float line_height = brush_.LineHeight(kTextSize);
	sf::Vector2f footer(origin.x, origin.y + layout_.PanelHeight() -
			line_height * kFooterLineCount - kFooterGap);
	brush_.Draw(controller.message(), footer, sf::Color(120, 220, 255),
			kTextSize);
	footer.y += line_height;
	brush_.Draw(notice, footer, sf::Color(140, 255, 140), kTextSize);
	footer.y += line_height;
	brush_.Draw(HintLine(game), footer, sf::Color(255, 180, 90), kTextSize);
	footer.y += line_height + kFooterGap;
	brush_.Draw(keys_hint, footer, sf::Color(150, 150, 150), kSmallSize);
}

std::string InfoPanelPainter::HeaderLine(const GameSession& session,
		const std::string& view_mode_name) const {
	const Level& game = session.level();
	std::string text = session.settings().ModeName() + " | Level " +
			std::to_string(session.level_index() + 1);
	const std::optional<int> level_count = session.LevelCount();
	if (level_count.has_value()) {
		text += "/" + std::to_string(*level_count);
	}
	text += " | Turn " + std::to_string(game.turn_number());
	const std::optional<int> turn_limit = game.turn_limit();
	if (turn_limit.has_value()) {
		text += "/" + std::to_string(*turn_limit);
	}
	return text + " | View: " + view_mode_name;
}

std::string InfoPanelPainter::DifficultyLine(const GameSession& session) const {
	const Difficulty& difficulty = session.settings().difficulty();
	std::string text = "Difficulty: " + difficulty.LevelName();
	for (DifficultyModifier modifier : difficulty.modifiers()) {
		text += " | " + difficulty.ModifierName(modifier);
	}
	return text;
}

std::vector<std::string> InfoPanelPainter::PlayerLines(const Level& game,
		const PlayerActionController& controller, ViewMode mode) const {
	std::vector<std::string> lines;
	const Robot& player = game.player();
	const std::optional<Position> position = game.field().FindRobot(player);
	if (!position.has_value()) {
		return lines;
	}
	lines = DescribeRobot(RobotSymbol(player, player, mode), player,
			position->column(), position->row());
	lines.push_back("  Moves left " + std::to_string(player.movement().current()) +
			"/" + std::to_string(player.speed()) + " | Vision " +
			std::to_string(player.vision_range()) + " | EXP " +
			std::to_string(player.experience().current()) + "/" +
			std::to_string(player.experience().required_for_next_rank()));

	lines.push_back("Abilities:");
	const std::optional<int> selected = controller.selected_ability();
	for (int index = 0; index < player.abilities().size(); ++index) {
		const std::string marker =
				selected.has_value() && *selected == index ? "> " : "  ";
		lines.push_back(marker + "[" + std::to_string(index + 1) + "] " +
				player.abilities().At(index).Describe());
	}

	const Inventory* inventory = player.inventory();
	if (inventory != nullptr) {
		lines.push_back(inventory->IsEmpty() ? "Items: none" : "Items:");
		for (int index = 0; index < inventory->size(); ++index) {
			lines.push_back("  (" + std::to_string(index + 1) + ") " +
					inventory->At(index).Describe());
		}
	}
	return lines;
}

std::vector<std::string> InfoPanelPainter::VisibleRobotLines(
		const Level& game, ViewMode mode) const {
	std::vector<std::string> lines = {"Visible robots:"};
	const GameField& field = game.field();
	const VisibilitySystem& visibility = game.visibility();
	for (int row = 0; row < field.height(); ++row) {
		for (int column = 0; column < field.width(); ++column) {
			const Robot* occupant = field.CellAt(column, row).occupant();
			if (occupant == nullptr || occupant == &game.player() ||
					!visibility.IsVisible(column, row)) {
				continue;
			}
			const std::vector<std::string> robot_lines = DescribeRobot(
					RobotSymbol(*occupant, game.player(), mode), *occupant, column,
					row);
			lines.insert(lines.end(), robot_lines.begin(), robot_lines.end());
		}
	}
	return lines;
}

std::string InfoPanelPainter::RobotSymbol(const Robot& robot,
		const Robot& player, ViewMode mode) const {
	return appearances_.Get(mode, classifier_.RobotKind(robot, player)).symbol();
}

std::vector<std::string> InfoPanelPainter::DescribeRobot(
		const std::string& symbol, const Robot& robot, int column, int row) const {
	std::vector<std::string> lines = {
		symbol + " " + robot.name() + " (" + std::to_string(column) + ", " +
				std::to_string(row) + ") rank " + std::to_string(robot.rank()),
		"  HP " + std::to_string(robot.health().current()) + "/" +
				std::to_string(robot.health().maximum()) +
				" | EN " + std::to_string(robot.energy().current()) + "/" +
				std::to_string(robot.energy().maximum()) +
				" | ATK " + std::to_string(robot.attack_power()) +
				" | SPD " + std::to_string(robot.speed())
	};
	const std::string statuses = DescribeStatuses(robot);
	if (!statuses.empty()) {
		lines.push_back("  Statuses:" + statuses);
	}
	return lines;
}

std::string InfoPanelPainter::DescribeStatuses(const Robot& robot) const {
	std::string text;
	const StatusList& statuses = robot.statuses();
	for (int index = 0; index < statuses.size(); ++index) {
		if (!statuses.At(index).IsExpired()) {
			text += ' ' + statuses.At(index).Describe();
		}
	}
	return text;
}

std::string InfoPanelPainter::HintLine(const Level& game) const {
	if (game.CanPlayerAct() && !game.player().CanMove()) {
		return "Cannot walk any more this turn: use an ability or an item, "
				"or end the turn.";
	}
	return "";
}

void InfoPanelPainter::DrawLines(const std::vector<std::string>& lines,
		sf::Vector2f origin, sf::Color color) const {
	const float line_height = brush_.LineHeight(kTextSize);
	for (const std::string& line : lines) {
		brush_.Draw(line, origin, color, kTextSize);
		origin.y += line_height;
	}
}
