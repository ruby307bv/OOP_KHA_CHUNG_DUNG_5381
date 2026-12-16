#include "position.h"

#include <algorithm>
#include <cstdlib>

Position::Position(int column, int row) : column_(column), row_(row) {
}

int Position::column() const {
	return column_;
}

int Position::row() const {
	return row_;
}

Position Position::Shifted(Direction direction) const {
	switch (direction) {
		case Direction::kUp:
			return Position(column_, row_ - 1);
		case Direction::kDown:
			return Position(column_, row_ + 1);
		case Direction::kLeft:
			return Position(column_ - 1, row_);
		case Direction::kRight:
			return Position(column_ + 1, row_);
		case Direction::kNone:
			break;
	}
	return *this;
}

int Position::DistanceTo(const Position& other) const {
	return std::max(std::abs(column_ - other.column_),
			std::abs(row_ - other.row_));
}
