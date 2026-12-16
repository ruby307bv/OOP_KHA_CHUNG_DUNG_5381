#include "overlay_painter.h"

#include <algorithm>

#include <SFML/Graphics/RectangleShape.hpp>

#include "text_brush.h"

OverlayPainter::OverlayPainter(sf::RenderWindow& window,
		const TextBrush& brush)
		: window_(window), brush_(brush) {
}

void OverlayPainter::Draw(const std::string& title,
		const std::vector<std::string>& lines, const std::string& footer) const {
	const sf::Vector2f window_size(static_cast<float>(window_.getSize().x),
			static_cast<float>(window_.getSize().y));

	sf::RectangleShape shade(window_size);
	shade.setFillColor(sf::Color(0, 0, 0, 150));
	window_.draw(shade);

	const float title_height = brush_.LineHeight(kTitleSize);
	const float line_height = brush_.LineHeight(kTextSize);
	const float width = BoxWidth(title, lines, footer) + kPadding * 2;
	const float height = kPadding * 2 + title_height + line_height / 2 +
			line_height * (lines.size() + 1);
	const sf::Vector2f corner((window_size.x - width) / 2,
			(window_size.y - height) / 2);

	sf::RectangleShape box(sf::Vector2f(width, height));
	box.setPosition(corner);
	box.setFillColor(sf::Color(30, 30, 45));
	box.setOutlineThickness(2.0f);
	box.setOutlineColor(sf::Color(255, 230, 120));
	window_.draw(box);

	sf::Vector2f cursor(corner.x + kPadding, corner.y + kPadding);
	brush_.Draw(title, cursor, sf::Color(255, 230, 120), kTitleSize);
	cursor.y += title_height + line_height / 2;
	for (const std::string& line : lines) {
		brush_.Draw(line, cursor, sf::Color::White, kTextSize);
		cursor.y += line_height;
	}
	brush_.Draw(footer, cursor, sf::Color(150, 150, 150), kTextSize);
}

float OverlayPainter::BoxWidth(const std::string& title,
		const std::vector<std::string>& lines, const std::string& footer) const {
	float width = std::max(brush_.TextWidth(title, kTitleSize),
			brush_.TextWidth(footer, kTextSize));
	for (const std::string& line : lines) {
		width = std::max(width, brush_.TextWidth(line, kTextSize));
	}
	return width;
}
