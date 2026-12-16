#include "field_painter.h"

#include <cstdint>

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>

#include "appearance_table.h"
#include "cell.h"
#include "entity_appearance.h"
#include "rgb_color.h"
#include "level.h"
#include "game_field.h"
#include "robot.h"
#include "screen_layout.h"
#include "text_brush.h"
#include "view_mode_highlighter.h"
#include "visibility_system.h"

FieldPainter::FieldPainter(sf::RenderWindow& window, const TextBrush& brush,
		const ScreenLayout& layout, const AppearanceTable& appearances)
		: window_(window),
			brush_(brush),
			layout_(layout),
			appearances_(appearances) {
}

void FieldPainter::Draw(const Level& game,
		const ViewModeHighlighter& highlighter) const {
	const float title_offset = brush_.LineHeight(kTitleSize) + 2.0f;
	const sf::Vector2f known_origin = layout_.KnownMapOrigin();
	const sf::Vector2f full_origin = layout_.FullMapOrigin();
	brush_.Draw("Known map", {known_origin.x, known_origin.y - title_offset},
			sf::Color::White, kTitleSize);
	brush_.Draw("Full map", {full_origin.x, full_origin.y - title_offset},
			sf::Color::White, kTitleSize);
	DrawMap(game, highlighter, known_origin, false);
	DrawMap(game, highlighter, full_origin, true);
}

void FieldPainter::DrawMap(const Level& game,
		const ViewModeHighlighter& highlighter, sf::Vector2f origin,
		bool full_knowledge) const {
	const GameField& field = game.field();
	const VisibilitySystem& visibility = game.visibility();
	const ViewMode mode = highlighter.mode();
	const EntityAppearance& hidden =
			appearances_.Get(mode, EntityKind::kHidden);
	for (int row = 0; row < field.height(); ++row) {
		for (int column = 0; column < field.width(); ++column) {
			const sf::Vector2f corner = layout_.CellCorner(origin, column, row);
			const Cell& cell = field.CellAt(column, row);
			const bool visible = full_knowledge || visibility.IsVisible(column, row);
			const bool remembered = visibility.IsRemembered(column, row);

			if (!visible && !remembered) {
				DrawCellBackground(corner, sf::Color(15, 15, 20), HighlightKind::kNone);
				DrawSymbol(corner, hidden.symbol(), ToSfml(hidden.color()));
				continue;
			}

			const sf::Color fill =
					visible ? TerrainColor(cell) : Dimmed(TerrainColor(cell));
			DrawCellBackground(corner, fill,
					highlighter.HighlightFor(cell, game.player(), visible));
			if (visible && cell.IsOccupied()) {
				DrawRobot(corner, *cell.occupant(), game.player(), mode);
			} else {
				DrawTerrainSymbol(corner, cell, mode);
			}
		}
	}
}

void FieldPainter::DrawCellBackground(sf::Vector2f corner, sf::Color fill,
		HighlightKind highlight) const {
	const float size = layout_.cell_size();
	sf::RectangleShape shape(sf::Vector2f(size - 2.0f, size - 2.0f));
	shape.setPosition({corner.x + 1.0f, corner.y + 1.0f});
	shape.setFillColor(fill);
	if (highlight != HighlightKind::kNone) {
		shape.setOutlineThickness(-kOutlineThickness);
		shape.setOutlineColor(HighlightColor(highlight));
	}
	window_.draw(shape);
}

void FieldPainter::DrawRobot(sf::Vector2f corner, const Robot& robot,
		const Robot& player, ViewMode mode) const {
	const float size = layout_.cell_size();
	const float radius = size * 0.35f;
	sf::CircleShape shape(radius);
	shape.setPosition({corner.x + size / 2.0f - radius,
			corner.y + size / 2.0f - radius});
	shape.setFillColor(RobotColor(robot, player));
	window_.draw(shape);
	const EntityAppearance& appearance =
			appearances_.Get(mode, classifier_.RobotKind(robot, player));
	DrawSymbol(corner, appearance.symbol(), ToSfml(appearance.color()));
}

void FieldPainter::DrawTerrainSymbol(sf::Vector2f corner, const Cell& cell,
		ViewMode mode) const {
	const EntityAppearance& status_mark =
			appearances_.Get(mode, EntityKind::kStatusCell);
	const EntityAppearance& appearance =
			cell.HasStatuses() && !status_mark.symbol().empty()
					? status_mark
					: appearances_.Get(mode, classifier_.TerrainKind(cell));
	DrawSymbol(corner, appearance.SymbolWith(cell.traversal_difficulty()),
			ToSfml(appearance.color()));
}

void FieldPainter::DrawSymbol(sf::Vector2f corner, const std::string& symbol,
		sf::Color color) const {
	if (symbol.empty()) {
		return;
	}
	const float half = layout_.cell_size() / 2.0f;
	brush_.DrawCentered(symbol, {corner.x + half, corner.y + half}, color,
			kSymbolSize);
}

sf::Color FieldPainter::TerrainColor(const Cell& cell) const {
	if (cell.HasFactory()) {
		return sf::Color(110, 60, 140);
	}
	if (!cell.IsPassable()) {
		return sf::Color(70, 70, 75);
	}
	if (cell.IsSlow()) {
		const int step = cell.traversal_difficulty() * 18;
		return sf::Color(150 - step, 120 - step, 60);
	}
	return sf::Color(60, 110, 60);
}

sf::Color FieldPainter::RobotColor(const Robot& robot,
		const Robot& player) const {
	if (&robot == &player) {
		return sf::Color(120, 200, 255);
	}
	return robot.IsAllyOf(player) ? sf::Color(140, 230, 140)
			: sf::Color(240, 90, 80);
}

sf::Color FieldPainter::HighlightColor(HighlightKind highlight) const {
	switch (highlight) {
		case HighlightKind::kEnemy:
			return sf::Color(255, 40, 40);
		case HighlightKind::kImpassable:
			return sf::Color(255, 210, 0);
		case HighlightKind::kStatusCell:
			return sf::Color(255, 0, 255);
		case HighlightKind::kNone:
			break;
	}
	return sf::Color::Transparent;
}

sf::Color FieldPainter::ToSfml(const RgbColor& color) const {
	return sf::Color(static_cast<std::uint8_t>(color.red()),
			static_cast<std::uint8_t>(color.green()),
			static_cast<std::uint8_t>(color.blue()));
}

sf::Color FieldPainter::Dimmed(sf::Color color) const {
	return sf::Color(color.r / 2, color.g / 2, color.b / 2);
}
