#include "text_brush.h"

#include <filesystem>
#include <stdexcept>

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/Text.hpp>

TextBrush::TextBrush(sf::RenderWindow& window) : window_(window) {
	for (const std::string& path : FontCandidates()) {
		if (std::filesystem::exists(path) && font_.openFromFile(path)) {
			return;
		}
	}
	throw std::runtime_error(
			"No font found: put a monospace font named font.ttf next to the "
			"program or install fonts-dejavu-core");
}

void TextBrush::Draw(const std::string& text, sf::Vector2f position,
		sf::Color color, unsigned int size) const {
	sf::Text shape(font_, text, size);
	shape.setFillColor(color);
	shape.setPosition(position);
	window_.draw(shape);
}

void TextBrush::DrawCentered(const std::string& text, sf::Vector2f center,
		sf::Color color, unsigned int size) const {
	sf::Text shape(font_, text, size);
	shape.setFillColor(color);
	const sf::FloatRect bounds = shape.getLocalBounds();
	shape.setOrigin(bounds.position + bounds.size / 2.0f);
	shape.setPosition(center);
	window_.draw(shape);
}

float TextBrush::LineHeight(unsigned int size) const {
	return font_.getLineSpacing(size);
}

float TextBrush::TextWidth(const std::string& text, unsigned int size) const {
	const sf::Text shape(font_, text, size);
	return shape.getLocalBounds().size.x;
}

std::vector<std::string> TextBrush::FontCandidates() const {
	return {
		"font.ttf",
		"/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
		"/usr/share/fonts/TTF/DejaVuSansMono.ttf",
		"/mnt/c/Windows/Fonts/consola.ttf",
		"C:/Windows/Fonts/consola.ttf"
	};
}
