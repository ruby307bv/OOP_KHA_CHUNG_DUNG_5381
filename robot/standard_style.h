#ifndef ROBOT_LAB_STANDARD_STYLE_H_
#define ROBOT_LAB_STANDARD_STYLE_H_

#include <optional>
#include <string>

#include "appearance_table.h"

class StandardStyle {
public:
	StandardStyle();

	const AppearanceTable& table() const;

	const std::optional<std::string>& warning() const;

private:
	AppearanceTable CreateTable() const;

	AppearanceTable table_;
	std::optional<std::string> warning_;
};

#endif
