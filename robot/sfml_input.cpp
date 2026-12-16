#include "sfml_input.h"

#include <string>

#include <SFML/Window/Mouse.hpp>

#include "direction.h"
#include "key_bindings.h"
#include "player_command_type.h"
#include "screen_layout.h"

SfmlInput::SfmlInput(sf::RenderWindow& window, const ScreenLayout& layout,
		const KeyBindings& bindings)
		: window_(window), layout_(layout), bindings_(bindings) {
}

std::vector<PlayerCommand> SfmlInput::PollCommands() {
	std::vector<PlayerCommand> commands;
	while (const std::optional<sf::Event> event = window_.pollEvent()) {
		const std::optional<PlayerCommand> command = Translate(*event);
		if (command.has_value()) {
			commands.push_back(*command);
		}
	}
	return commands;
}

std::optional<PlayerCommand> SfmlInput::Translate(const sf::Event& event) const {
	if (event.is<sf::Event::Closed>()) {
		return PlayerCommand(PlayerCommandType::kExit);
	}
	if (const auto* key_press = event.getIf<sf::Event::KeyPressed>()) {
		const std::optional<std::string> name = key_names_.NameOf(key_press->code);
		if (!name.has_value()) {
			return std::nullopt;
		}
		return bindings_.CommandFor(*name);
	}
	if (const auto* click = event.getIf<sf::Event::MouseButtonPressed>()) {
		return TranslateClick(*click);
	}
	return std::nullopt;
}

std::optional<PlayerCommand> SfmlInput::TranslateClick(
		const sf::Event::MouseButtonPressed& click) const {
	if (click.button == sf::Mouse::Button::Right) {
		return PlayerCommand(PlayerCommandType::kCancel);
	}
	if (click.button != sf::Mouse::Button::Left) {
		return std::nullopt;
	}
	const sf::Vector2f pixel = window_.mapPixelToCoords(click.position);
	const std::optional<Position> cell = layout_.CellAtPixel(pixel);
	if (!cell.has_value()) {
		return std::nullopt;
	}
	return PlayerCommand(PlayerCommandType::kTargetCell, Direction::kNone, 0,
			*cell);
}
