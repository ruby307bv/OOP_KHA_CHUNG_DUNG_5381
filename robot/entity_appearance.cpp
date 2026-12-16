#include "entity_appearance.h"

#include <stdexcept>

EntityAppearance::EntityAppearance(const std::string& symbol,
		const RgbColor& color)
		: symbol_(Checked(symbol)), color_(color) {
}

const std::string& EntityAppearance::symbol() const {
	return symbol_;
}

const RgbColor& EntityAppearance::color() const {
	return color_;
}

std::string EntityAppearance::SymbolWith(int number) const {
	std::string text;
	for (char character : symbol_) {
		if (character == kNumberPlaceholder) {
			text += std::to_string(number);
		} else {
			text += character;
		}
	}
	return text;
}

const std::string& EntityAppearance::Checked(const std::string& symbol) const {
	if (static_cast<int>(symbol.size()) > kMaxSymbolLength) {
		throw std::invalid_argument("Symbol is too long");
	}
	for (char character : symbol) {
		if (character < '!' || character > '~') {
			throw std::invalid_argument("Symbol has a character that cannot be shown");
		}
	}
	return symbol;
}
