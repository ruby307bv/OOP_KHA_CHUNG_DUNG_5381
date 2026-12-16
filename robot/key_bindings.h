#ifndef ROBOT_LAB_KEY_BINDINGS_H_
#define ROBOT_LAB_KEY_BINDINGS_H_

#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "config_file_reader.h"
#include "input_action.h"
#include "player_command.h"

class KeyBindings {
public:
	KeyBindings();

	std::optional<std::string> LoadFromFile(const std::string& path,
			const std::set<std::string>& known_keys);

	std::optional<PlayerCommand> CommandFor(const std::string& key_name) const;

	std::string HintText() const;

	std::string KeyFor(InputAction action) const;

private:
	std::vector<InputAction> AllActions() const;
	std::string ActionName(InputAction action) const;
	std::optional<InputAction> ActionNamed(const std::string& name) const;
	PlayerCommand CommandOf(InputAction action) const;

	std::optional<std::string> Parse(const std::vector<std::string>& lines,
			const std::set<std::string>& known_keys,
			std::map<std::string, InputAction>& result) const;
	std::optional<std::string> ParseLine(const std::string& line,
			const std::set<std::string>& known_keys,
			std::map<std::string, InputAction>& result,
			std::set<InputAction>& bound_actions) const;

	ConfigFileReader file_reader_;
	std::map<std::string, InputAction> key_to_action_;
};

#endif
