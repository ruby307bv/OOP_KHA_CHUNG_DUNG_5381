#ifndef ROBOT_LAB_OVERLAY_PAINTER_H_
#define ROBOT_LAB_OVERLAY_PAINTER_H_

#include <string>
#include <vector>

#include <SFML/Graphics/RenderWindow.hpp>

class TextBrush;

class OverlayPainter {
public:
	OverlayPainter(sf::RenderWindow& window, const TextBrush& brush);

	void Draw(const std::string& title, const std::vector<std::string>& lines,
			const std::string& footer) const;

private:
	static constexpr unsigned int kTitleSize = 20;
	static constexpr unsigned int kTextSize = 16;
	static constexpr float kPadding = 20.0f;

	float BoxWidth(const std::string& title,
			const std::vector<std::string>& lines, const std::string& footer) const;

	sf::RenderWindow& window_;
	const TextBrush& brush_;
};

#endif
