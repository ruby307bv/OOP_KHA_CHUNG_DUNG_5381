#ifndef ROBOT_LAB_FIELD_PAINTER_H_
#define ROBOT_LAB_FIELD_PAINTER_H_

#include <string>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>

#include "entity_classifier.h"
#include "highlight_kind.h"
#include "view_mode.h"

class AppearanceTable;
class Cell;
class EntityAppearance;
class RgbColor;
class Level;
class Robot;
class ScreenLayout;
class TextBrush;
class ViewModeHighlighter;

class FieldPainter {
public:
	FieldPainter(sf::RenderWindow& window, const TextBrush& brush,
			const ScreenLayout& layout, const AppearanceTable& appearances);

	void Draw(const Level& game, const ViewModeHighlighter& highlighter) const;

private:
	static constexpr unsigned int kTitleSize = 16;
	static constexpr unsigned int kSymbolSize = 18;
	static constexpr float kOutlineThickness = 3.0f;

	void DrawMap(const Level& game, const ViewModeHighlighter& highlighter,
			sf::Vector2f origin, bool full_knowledge) const;

	void DrawCellBackground(sf::Vector2f corner, sf::Color fill,
			HighlightKind highlight) const;

	void DrawRobot(sf::Vector2f corner, const Robot& robot,
			const Robot& player, ViewMode mode) const;

	void DrawTerrainSymbol(sf::Vector2f corner, const Cell& cell,
			ViewMode mode) const;

	void DrawSymbol(sf::Vector2f corner, const std::string& symbol,
			sf::Color color) const;

	sf::Color ToSfml(const RgbColor& color) const;

	sf::Color TerrainColor(const Cell& cell) const;
	sf::Color RobotColor(const Robot& robot, const Robot& player) const;
	sf::Color HighlightColor(HighlightKind highlight) const;
	sf::Color Dimmed(sf::Color color) const;

	sf::RenderWindow& window_;
	const TextBrush& brush_;
	const ScreenLayout& layout_;
	const AppearanceTable& appearances_;
	EntityClassifier classifier_;
};

#endif
