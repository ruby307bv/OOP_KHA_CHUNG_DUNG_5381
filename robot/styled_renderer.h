#ifndef ROBOT_LAB_STYLED_RENDERER_H_
#define ROBOT_LAB_STYLED_RENDERER_H_

#include <optional>
#include <string>

#include <SFML/Graphics/RenderWindow.hpp>

#include "sfml_renderer.h"

class KeyBindings;
class Program;
class ScreenLayout;

template <typename Style>
class StyledRenderer {
public:
	StyledRenderer(sf::RenderWindow& window, const ScreenLayout& layout,
			const KeyBindings& bindings)
			: style_(), renderer_(window, layout, bindings, style_.table()) {
	}

	void Render(const Program& program) {
		renderer_.Render(program);
	}

	void NextViewMode() {
		renderer_.NextViewMode();
	}

	const std::optional<std::string>& StyleWarning() const {
		return style_.warning();
	}

private:
	Style style_;
	SfmlRenderer renderer_;
};

#endif
