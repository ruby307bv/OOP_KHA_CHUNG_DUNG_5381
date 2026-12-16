#include "view_mode_highlighter.h"

#include "cell.h"
#include "robot.h"

ViewModeHighlighter::ViewModeHighlighter() : mode_(ViewMode::kStandard) {
}

ViewMode ViewModeHighlighter::mode() const {
	return mode_;
}

std::string ViewModeHighlighter::ModeName() const {
	switch (mode_) {
		case ViewMode::kStandard:
			return "Standard";
		case ViewMode::kEnemies:
			return "Enemies (red)";
		case ViewMode::kImpassable:
			return "Impassable cells (yellow)";
		case ViewMode::kStatusCells:
			return "Status cells (magenta)";
	}
	return "";
}

void ViewModeHighlighter::Next() {
	switch (mode_) {
		case ViewMode::kStandard:
			mode_ = ViewMode::kEnemies;
			break;
		case ViewMode::kEnemies:
			mode_ = ViewMode::kImpassable;
			break;
		case ViewMode::kImpassable:
			mode_ = ViewMode::kStatusCells;
			break;
		case ViewMode::kStatusCells:
			mode_ = ViewMode::kStandard;
			break;
	}
}

HighlightKind ViewModeHighlighter::HighlightFor(const Cell& cell,
		const Robot& player, bool robots_visible) const {
	switch (mode_) {
		case ViewMode::kStandard:
			return HighlightKind::kNone;
		case ViewMode::kEnemies:
			if (robots_visible && cell.IsOccupied() &&
					!cell.occupant()->IsAllyOf(player)) {
				return HighlightKind::kEnemy;
			}
			return HighlightKind::kNone;
		case ViewMode::kImpassable:
			return cell.IsPassable() ? HighlightKind::kNone
					: HighlightKind::kImpassable;
		case ViewMode::kStatusCells:
			return cell.HasStatuses() ? HighlightKind::kStatusCell
					: HighlightKind::kNone;
	}
	return HighlightKind::kNone;
}
