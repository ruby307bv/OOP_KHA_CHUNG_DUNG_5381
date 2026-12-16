#include "entity_classifier.h"

#include "cell.h"
#include "robot.h"

EntityKind EntityClassifier::RobotKind(const Robot& robot,
		const Robot& player) const {
	if (&robot == &player) {
		return EntityKind::kPlayer;
	}
	return robot.IsAllyOf(player) ? EntityKind::kAlly : EntityKind::kEnemy;
}

EntityKind EntityClassifier::TerrainKind(const Cell& cell) const {
	if (cell.HasFactory()) {
		return EntityKind::kFactory;
	}
	if (!cell.IsPassable()) {
		return EntityKind::kWall;
	}
	return cell.IsSlow() ? EntityKind::kSlowTerrain : EntityKind::kPlainTerrain;
}
