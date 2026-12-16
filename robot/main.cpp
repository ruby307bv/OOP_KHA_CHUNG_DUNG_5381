#include <exception>
#include <iostream>
#include <optional>
#include <string>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowEnums.hpp>

#include "application.h"
#include "file_style.h"
#include "key_bindings.h"
#include "level.h"
#include "program.h"
#include "screen_layout.h"
#include "sfml_input.h"
#include "sfml_key_names.h"
#include "standard_style.h"
#include "styled_renderer.h"

using Renderer = StyledRenderer<FileStyle>;

int main(int argc, char* argv[]) {
	try {
		std::optional<unsigned int> fixed_seed;
		if (argc > 1) {
			fixed_seed = static_cast<unsigned int>(std::stoul(argv[1]));
		}

		KeyBindings bindings;
		const std::optional<std::string> controls_warning =
				bindings.LoadFromFile("controls.txt", SfmlKeyNames().AllNames());

		const ScreenLayout layout(Level::kMaxWidth, Level::kMaxHeight);
		sf::RenderWindow window(
				sf::VideoMode({layout.WindowWidth(), layout.WindowHeight()}),
				"Robot battle", sf::Style::Titlebar | sf::Style::Close);
		window.setFramerateLimit(30);

		SfmlInput input(window, layout, bindings);
		Renderer renderer(window, layout, bindings);

		const std::string notice = controls_warning.value_or("") +
				(controls_warning.has_value() && renderer.StyleWarning().has_value()
						? "\n"
						: "") +
				renderer.StyleWarning().value_or("");
		Program program(notice, fixed_seed);

		Application<SfmlInput, Renderer> application(program, input, renderer);
		application.Run();
	} catch (const std::exception& error) {
		std::cerr << "Error: " << error.what() << '\n';
		return 1;
	}
	return 0;
}
