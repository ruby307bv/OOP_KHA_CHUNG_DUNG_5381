#ifndef ROBOT_LAB_VIEW_MODE_HIGHLIGHTER_H_
#define ROBOT_LAB_VIEW_MODE_HIGHLIGHTER_H_

#include <string>

#include "highlight_kind.h"
#include "view_mode.h"

class Cell;
class Robot;

class ViewModeHighlighter {
public:
	ViewModeHighlighter();

	ViewMode mode() const;
	std::string ModeName() const;

	void Next();

	HighlightKind HighlightFor(const Cell& cell, const Robot& player,
			bool robots_visible) const;

private:
	ViewMode mode_;
};

#endif
