#ifndef ROBOT_LAB_INFO_PANEL_PAINTER_H_
#define ROBOT_LAB_INFO_PANEL_PAINTER_H_

#include <string>
#include <vector>

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

#include "entity_classifier.h"
#include "view_mode.h"

class AppearanceTable;
class GameSession;
class Level;
class PlayerActionController;
class Robot;
class ScreenLayout;
class TextBrush;

class InfoPanelPainter {
public:
	InfoPanelPainter(const TextBrush& brush, const ScreenLayout& layout,
			const AppearanceTable& appearances);

	void Draw(const GameSession& session, ViewMode mode,
			const std::string& view_mode_name,
			const std::string& notice, const std::string& keys_hint) const;

private:
	static constexpr unsigned int kTextSize = 14;
	static constexpr unsigned int kHeaderSize = 16;
	static constexpr unsigned int kSmallSize = 13;
	static constexpr int kFooterLineCount = 4;
	static constexpr float kFooterGap = 6.0f;

	std::string HeaderLine(const GameSession& session,
			const std::string& view_mode_name) const;
	std::string DifficultyLine(const GameSession& session) const;

	std::vector<std::string> PlayerLines(const Level& game,
			const PlayerActionController& controller, ViewMode mode) const;

	std::vector<std::string> VisibleRobotLines(const Level& game,
			ViewMode mode) const;

	std::string RobotSymbol(const Robot& robot, const Robot& player,
			ViewMode mode) const;

	std::vector<std::string> DescribeRobot(const std::string& symbol,
			const Robot& robot, int column, int row) const;

	std::string DescribeStatuses(const Robot& robot) const;

	std::string HintLine(const Level& game) const;

	void DrawLines(const std::vector<std::string>& lines, sf::Vector2f origin,
			sf::Color color) const;

	const TextBrush& brush_;
	const ScreenLayout& layout_;
	const AppearanceTable& appearances_;
	EntityClassifier classifier_;
};

#endif
