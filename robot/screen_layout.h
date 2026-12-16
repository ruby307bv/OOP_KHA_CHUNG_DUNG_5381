#ifndef ROBOT_LAB_SCREEN_LAYOUT_H_
#define ROBOT_LAB_SCREEN_LAYOUT_H_

#include <optional>

#include <SFML/System/Vector2.hpp>

#include "position.h"

class ScreenLayout {
public:
	ScreenLayout(int columns, int rows);

	unsigned int WindowWidth() const;
	unsigned int WindowHeight() const;

	float cell_size() const;
	float PanelHeight() const;

	sf::Vector2f KnownMapOrigin() const;
	sf::Vector2f FullMapOrigin() const;
	sf::Vector2f PanelOrigin() const;

	sf::Vector2f CellCorner(sf::Vector2f map_origin, int column, int row) const;

	std::optional<Position> CellAtPixel(sf::Vector2f pixel) const;

private:
	static constexpr float kCellSize = 40.0f;
	static constexpr float kMargin = 16.0f;
	static constexpr float kMapGap = 32.0f;
	static constexpr float kTitleHeight = 24.0f;
	static constexpr float kPanelHeight = 370.0f;
	static constexpr float kMinWindowWidth = 1000.0f;

	std::optional<Position> CellInMap(sf::Vector2f map_origin,
			sf::Vector2f pixel) const;

	float MapWidth() const;
	float MapHeight() const;

	int columns_;
	int rows_;
};

#endif
