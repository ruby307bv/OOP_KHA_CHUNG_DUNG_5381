#ifndef ROBOT_LAB_RANDOM_GENERATOR_H_
#define ROBOT_LAB_RANDOM_GENERATOR_H_

#include <random>
#include <string>

class RandomGenerator {
public:
	explicit RandomGenerator(unsigned int seed);

	int NextInt(int minimum, int maximum);

	std::string State() const;
	void RestoreState(const std::string& state);

private:
	std::mt19937 engine_;
};

#endif
