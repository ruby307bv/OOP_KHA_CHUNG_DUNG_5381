#ifndef ROBOT_LAB_SFML_RENDERER_H_
#define ROBOT_LAB_SFML_RENDERER_H_

#include <string>
#include <vector>

#include <SFML/Graphics/RenderWindow.hpp>

#include "field_painter.h"
#include "info_panel_painter.h"
#include "overlay_painter.h"
#include "result_messages.h"
#include "text_brush.h"
#include "view_mode_highlighter.h"

class AppearanceTable;
class GameSession;
class KeyBindings;
class Program;
class ScreenLayout;

class SfmlRenderer {
public:
	SfmlRenderer(sf::RenderWindow& window, const ScreenLayout& layout,
			const KeyBindings& bindings, const AppearanceTable& appearances);

	void Render(const Program& program);

	void NextViewMode();

private:
	void DrawMenu(const Program& program) const;
	void DrawSession(const GameSession& session,
			const std::string& notice) const;
	void DrawOverlay(const GameSession& session) const;
	std::vector<std::string> NumberedLines(
			const std::vector<std::string>& options) const;

	sf::RenderWindow& window_;
	const ScreenLayout& layout_;
	const KeyBindings& bindings_;
	TextBrush brush_;
	FieldPainter field_painter_;
	InfoPanelPainter panel_painter_;
	OverlayPainter overlay_painter_;
	ViewModeHighlighter highlighter_;
	ResultMessages messages_;
};

#endif
