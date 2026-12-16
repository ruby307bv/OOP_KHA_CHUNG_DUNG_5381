#ifndef ROBOT_LAB_ENTITY_CLASSIFIER_H_
#define ROBOT_LAB_ENTITY_CLASSIFIER_H_

#include "entity_kind.h"

class Cell;
class Robot;

class EntityClassifier {
public:
	EntityKind RobotKind(const Robot& robot, const Robot& player) const;

	EntityKind TerrainKind(const Cell& cell) const;
};

#endif
