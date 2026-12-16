#ifndef ROBOT_LAB_ENTITY_APPEARANCE_H_
#define ROBOT_LAB_ENTITY_APPEARANCE_H_

#include <string>

#include "rgb_color.h"

class EntityAppearance {
public:
	static constexpr int kMaxSymbolLength = 3;
	static constexpr char kNumberPlaceholder = '%';

	EntityAppearance(const std::string& symbol, const RgbColor& color);

	const std::string& symbol() const;
	const RgbColor& color() const;

	std::string SymbolWith(int number) const;

private:
	const std::string& Checked(const std::string& symbol) const;

	std::string symbol_;
	RgbColor color_;
};

#endif
