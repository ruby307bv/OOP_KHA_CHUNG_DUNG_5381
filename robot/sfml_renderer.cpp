#include "sfml_renderer.h"

#include "difficulty.h"
#include "game_session.h"
#include "game_settings.h"
#include "game_state.h"
#include "input_action.h"
#include "key_bindings.h"
#include "level.h"
#include "main_menu.h"
#include "program.h"
#include "screen_layout.h"
#include "session_state.h"

SfmlRenderer::SfmlRenderer(sf::RenderWindow& window, const ScreenLayout& layout,
		const KeyBindings& bindings, const AppearanceTable& appearances)
		: window_(window),
			layout_(layout),
			bindings_(bindings),
			brush_(window),
			field_painter_(window, brush_, layout, appearances),
			panel_painter_(brush_, layout, appearances),
			overlay_painter_(window, brush_) {
}

void SfmlRenderer::Render(const Program& program) {
	window_.clear(sf::Color(20, 20, 28));
	const GameSession* session = program.session();
	if (session == nullptr) {
		DrawMenu(program);
	} else {
		DrawSession(*session, program.notice());
	}
	window_.display();
}

void SfmlRenderer::NextViewMode() {
	highlighter_.Next();
}

void SfmlRenderer::DrawMenu(const Program& program) const {
	const MainMenu& menu = program.menu();
	const float line_height = brush_.LineHeight(16);
	brush_.Draw(program.notice(),
			{16.0f, layout_.WindowHeight() - line_height * 3.0f},
			sf::Color(255, 180, 90), 16);
	overlay_painter_.Draw(menu.Title(), NumberedLines(menu.Options()),
			"Press 1-" + std::to_string(menu.Options().size()) + " to choose, " +
					bindings_.KeyFor(InputAction::kCancel) + " to go back, " +
					bindings_.KeyFor(InputAction::kLoad) + " to load.");
}

void SfmlRenderer::DrawSession(const GameSession& session,
		const std::string& notice) const {
	field_painter_.Draw(session.level(), highlighter_);
	panel_painter_.Draw(session, highlighter_.mode(), highlighter_.ModeName(),
			notice, bindings_.HintText());
	DrawOverlay(session);
}

void SfmlRenderer::DrawOverlay(const GameSession& session) const {
	const Level& level = session.level();
	const std::string menu_key = bindings_.KeyFor(InputAction::kToMenu);
	if (level.HasPendingChoice()) {
		const std::vector<std::string> options = level.ChoiceOptions();
		overlay_painter_.Draw(level.ChoiceTitle(), NumberedLines(options),
				"Press 1-" + std::to_string(options.size()) + " to choose.");
		return;
	}
	switch (session.state()) {
		case SessionState::kPlaying:
			return;
		case SessionState::kLevelPassed: {
			const bool keeps_statuses = session.settings().difficulty().Has(
					DifficultyModifier::kStatusesKeptBetweenLevels);
			overlay_painter_.Draw(
					"Level " + std::to_string(session.level_index() + 1) + " passed!",
					{"Rank, abilities, experience and health are kept.",
							keeps_statuses ? "Energy is refilled, statuses stay."
									: "Energy is refilled and statuses are removed."},
					"Press " + bindings_.KeyFor(InputAction::kEndTurn) + " or " +
							bindings_.KeyFor(InputAction::kSlot1) +
							" for the next level.");
			return;
		}
		case SessionState::kWon:
			overlay_painter_.Draw("All levels passed. You win!", {},
					"Press " + menu_key + " to return to the menu.");
			return;
		case SessionState::kLost:
			overlay_painter_.Draw(messages_.Describe(level.state()), {},
					"Press " + menu_key + " to return to the menu.");
			return;
	}
}

std::vector<std::string> SfmlRenderer::NumberedLines(
		const std::vector<std::string>& options) const {
	std::vector<std::string> lines;
	for (std::size_t index = 0; index < options.size(); ++index) {
		lines.push_back(std::to_string(index + 1) + ". " + options[index]);
	}
	return lines;
}
