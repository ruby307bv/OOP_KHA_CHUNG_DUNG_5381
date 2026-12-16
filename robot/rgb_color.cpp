#include "rgb_color.h"

#include <stdexcept>

RgbColor::RgbColor(int red, int green, int blue)
		: red_(Checked(red)), green_(Checked(green)), blue_(Checked(blue)) {
}

int RgbColor::red() const {
	return red_;
}

int RgbColor::green() const {
	return green_;
}

int RgbColor::blue() const {
	return blue_;
}

int RgbColor::Checked(int component) const {
	if (component < 0 || component > kMaxComponent) {
		throw std::invalid_argument("Color component must be in [0, 255]");
	}
	return component;
}
