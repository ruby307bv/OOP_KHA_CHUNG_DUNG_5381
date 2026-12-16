#include "file_style.h"

#include <sstream>
#include <stdexcept>

#include "entity_appearance.h"
#include "rgb_color.h"
#include "standard_style.h"

FileStyle::FileStyle() : table_(StandardStyle().table()) {
	const std::string path = kPath;
	const std::vector<std::string> lines = file_reader_.ReadMeaningfulLines(path);
	if (lines.empty()) {
		warning_ = "Style file '" + path +
				"' is missing or empty. The standard style is used.";
		return;
	}
	AppearanceTable loaded = table_;
	const std::optional<std::string> error = Parse(lines, loaded);
	if (error.has_value()) {
		warning_ = "Style file '" + path + "': " + *error +
				" The standard style is used.";
		return;
	}
	table_ = loaded;
}

const AppearanceTable& FileStyle::table() const {
	return table_;
}

const std::optional<std::string>& FileStyle::warning() const {
	return warning_;
}

std::optional<std::string> FileStyle::Parse(
		const std::vector<std::string>& lines, AppearanceTable& result) const {
	Assigned assigned;
	for (const std::string& line : lines) {
		const std::optional<std::string> error = ParseLine(line, result, assigned);
		if (error.has_value()) {
			return error;
		}
	}
	return std::nullopt;
}

std::optional<std::string> FileStyle::ParseLine(const std::string& line,
		AppearanceTable& result, Assigned& assigned) const {
	std::istringstream stream(line);
	std::string mode_name;
	std::string kind_name;
	std::string symbol;
	int red = 0;
	int green = 0;
	int blue = 0;
	std::string extra;
	if (!(stream >> mode_name >> kind_name >> symbol >> red >> green >> blue) ||
			(stream >> extra)) {
		return "line '" + line +
				"' must be: mode entity symbol red green blue.";
	}
	const std::optional<std::vector<ViewMode>> modes =
			ModesNamed(mode_name, result);
	if (!modes.has_value()) {
		return "unknown view mode '" + mode_name + "'.";
	}
	const std::optional<EntityKind> kind = KindNamed(kind_name);
	if (!kind.has_value()) {
		return "unknown entity '" + kind_name + "'.";
	}
	if (symbol == "none") {
		symbol.clear();
	}
	try {
		const EntityAppearance appearance(symbol, RgbColor(red, green, blue));
		for (ViewMode mode : *modes) {
			if (!assigned.insert({mode, *kind}).second) {
				return "entity '" + kind_name + "' is set twice for one view mode.";
			}
			result.Set(mode, *kind, appearance);
		}
	} catch (const std::invalid_argument& error) {
		return "line '" + line + "': " + error.what() + ".";
	}
	return std::nullopt;
}

std::optional<std::vector<ViewMode>> FileStyle::ModesNamed(
		const std::string& name, const AppearanceTable& table) const {
	if (name == "all") {
		return table.AllModes();
	}
	if (name == "standard") {
		return std::vector<ViewMode>{ViewMode::kStandard};
	}
	if (name == "enemies") {
		return std::vector<ViewMode>{ViewMode::kEnemies};
	}
	if (name == "impassable") {
		return std::vector<ViewMode>{ViewMode::kImpassable};
	}
	if (name == "status_cells") {
		return std::vector<ViewMode>{ViewMode::kStatusCells};
	}
	return std::nullopt;
}

std::optional<EntityKind> FileStyle::KindNamed(const std::string& name) const {
	if (name == "player") {
		return EntityKind::kPlayer;
	}
	if (name == "ally") {
		return EntityKind::kAlly;
	}
	if (name == "enemy") {
		return EntityKind::kEnemy;
	}
	if (name == "factory") {
		return EntityKind::kFactory;
	}
	if (name == "wall") {
		return EntityKind::kWall;
	}
	if (name == "slow_terrain") {
		return EntityKind::kSlowTerrain;
	}
	if (name == "plain_terrain") {
		return EntityKind::kPlainTerrain;
	}
	if (name == "status_cell") {
		return EntityKind::kStatusCell;
	}
	if (name == "hidden") {
		return EntityKind::kHidden;
	}
	return std::nullopt;
}
