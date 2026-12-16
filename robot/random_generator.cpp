#include "random_generator.h"

#include <sstream>
#include <stdexcept>

RandomGenerator::RandomGenerator(unsigned int seed) : engine_(seed) {
}

int RandomGenerator::NextInt(int minimum, int maximum) {
	if (minimum > maximum) {
		throw std::invalid_argument("Random range is empty");
	}
	std::uniform_int_distribution<int> distribution(minimum, maximum);
	return distribution(engine_);
}

std::string RandomGenerator::State() const {
	std::ostringstream stream;
	stream << engine_;
	return stream.str();
}

void RandomGenerator::RestoreState(const std::string& state) {
	std::istringstream stream(state);
	std::mt19937 restored;
	if (!(stream >> restored)) {
		throw std::invalid_argument("Saved random state is invalid");
	}
	engine_ = restored;
}
