#ifndef ROBOT_LAB_FILE_STYLE_H_
#define ROBOT_LAB_FILE_STYLE_H_

#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "appearance_table.h"
#include "config_file_reader.h"
#include "entity_kind.h"
#include "view_mode.h"

class FileStyle {
public:
	static constexpr const char* kPath = "style.txt";

	FileStyle();

	const AppearanceTable& table() const;
	const std::optional<std::string>& warning() const;

private:
	using Assigned = std::set<std::pair<ViewMode, EntityKind>>;

	std::optional<std::string> Parse(const std::vector<std::string>& lines,
			AppearanceTable& result) const;
	std::optional<std::string> ParseLine(const std::string& line,
			AppearanceTable& result, Assigned& assigned) const;

	std::optional<std::vector<ViewMode>> ModesNamed(const std::string& name,
			const AppearanceTable& table) const;
	std::optional<EntityKind> KindNamed(const std::string& name) const;

	ConfigFileReader file_reader_;
	AppearanceTable table_;
	std::optional<std::string> warning_;
};

#endif
