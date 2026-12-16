#ifndef ROBOT_LAB_SFML_INPUT_H_
#define ROBOT_LAB_SFML_INPUT_H_

#include <optional>
#include <vector>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

#include "player_command.h"
#include "sfml_key_names.h"

class KeyBindings;
class ScreenLayout;

class SfmlInput {
public:
	SfmlInput(sf::RenderWindow& window, const ScreenLayout& layout,
			const KeyBindings& bindings);

	std::vector<PlayerCommand> PollCommands();

private:
	std::optional<PlayerCommand> Translate(const sf::Event& event) const;
	std::optional<PlayerCommand> TranslateClick(
			const sf::Event::MouseButtonPressed& click) const;

	sf::RenderWindow& window_;
	const ScreenLayout& layout_;
	const KeyBindings& bindings_;
	SfmlKeyNames key_names_;
};

#endif
