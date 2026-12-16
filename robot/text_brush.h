#ifndef ROBOT_LAB_TEXT_BRUSH_H_
#define ROBOT_LAB_TEXT_BRUSH_H_

#include <string>
#include <vector>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>

class TextBrush {
public:
	explicit TextBrush(sf::RenderWindow& window);

	void Draw(const std::string& text, sf::Vector2f position, sf::Color color,
			unsigned int size) const;

	void DrawCentered(const std::string& text, sf::Vector2f center,
			sf::Color color, unsigned int size) const;

	float LineHeight(unsigned int size) const;

	float TextWidth(const std::string& text, unsigned int size) const;

private:
	std::vector<std::string> FontCandidates() const;

	sf::RenderWindow& window_;
	sf::Font font_;
};

#endif
