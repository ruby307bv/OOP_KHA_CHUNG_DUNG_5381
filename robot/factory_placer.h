#ifndef ROBOT_LAB_FACTORY_PLACER_H_
#define ROBOT_LAB_FACTORY_PLACER_H_

#include "position.h"

class Level;
class RandomGenerator;
class Robot;

class FactoryPlacer {
public:
	int Place(Level& level, int count, int spawn_interval,
			const Robot& blueprint, RandomGenerator& random) const;

private:
	static constexpr int kMaxPlacementTries = 500;

	bool PlaceOne(Level& level, int spawn_interval, const Robot& blueprint,
			RandomGenerator& random) const;

	bool CanHoldFactory(const Level& level, Position top_left) const;
};

#endif
