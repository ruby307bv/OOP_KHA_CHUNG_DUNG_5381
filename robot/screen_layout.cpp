#include "screen_layout.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

ScreenLayout::ScreenLayout(int columns, int rows)
		: columns_(columns), rows_(rows) {
	if (columns <= 0 || rows <= 0) {
		throw std::invalid_argument("Layout needs a non-empty field");
	}
}

unsigned int ScreenLayout::WindowWidth() const {
	const float maps_width = kMargin * 2 + MapWidth() * 2 + kMapGap;
	return static_cast<unsigned int>(std::max(maps_width, kMinWindowWidth));
}

unsigned int ScreenLayout::WindowHeight() const {
	return static_cast<unsigned int>(
			PanelOrigin().y + kPanelHeight + kMargin);
}

float ScreenLayout::cell_size() const {
	return kCellSize;
}

float ScreenLayout::PanelHeight() const {
	return kPanelHeight;
}

sf::Vector2f ScreenLayout::KnownMapOrigin() const {
	return sf::Vector2f(kMargin, kMargin + kTitleHeight);
}

sf::Vector2f ScreenLayout::FullMapOrigin() const {
	return sf::Vector2f(kMargin + MapWidth() + kMapGap, kMargin + kTitleHeight);
}

sf::Vector2f ScreenLayout::PanelOrigin() const {
	return sf::Vector2f(kMargin, KnownMapOrigin().y + MapHeight() + kMargin);
}

sf::Vector2f ScreenLayout::CellCorner(sf::Vector2f map_origin, int column,
		int row) const {
	return sf::Vector2f(map_origin.x + column * kCellSize,
			map_origin.y + row * kCellSize);
}

std::optional<Position> ScreenLayout::CellAtPixel(sf::Vector2f pixel) const {
	const std::optional<Position> known = CellInMap(KnownMapOrigin(), pixel);
	if (known.has_value()) {
		return known;
	}
	return CellInMap(FullMapOrigin(), pixel);
}

std::optional<Position> ScreenLayout::CellInMap(sf::Vector2f map_origin,
		sf::Vector2f pixel) const {
	const float local_x = pixel.x - map_origin.x;
	const float local_y = pixel.y - map_origin.y;
	if (local_x < 0 || local_y < 0) {
		return std::nullopt;
	}
	const int column = static_cast<int>(std::floor(local_x / kCellSize));
	const int row = static_cast<int>(std::floor(local_y / kCellSize));
	if (column >= columns_ || row >= rows_) {
		return std::nullopt;
	}
	return Position(column, row);
}

float ScreenLayout::MapWidth() const {
	return columns_ * kCellSize;
}

float ScreenLayout::MapHeight() const {
	return rows_ * kCellSize;
}
