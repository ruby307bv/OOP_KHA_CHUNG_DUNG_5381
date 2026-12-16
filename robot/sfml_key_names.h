#ifndef ROBOT_LAB_SFML_KEY_NAMES_H_
#define ROBOT_LAB_SFML_KEY_NAMES_H_

#include <map>
#include <optional>
#include <set>
#include <string>

#include <SFML/Window/Keyboard.hpp>

class SfmlKeyNames {
public:
	SfmlKeyNames();

	std::optional<std::string> NameOf(sf::Keyboard::Key key) const;

	std::set<std::string> AllNames() const;

private:
	void AddRange(sf::Keyboard::Key first, sf::Keyboard::Key last,
			char first_name);
	void AddNumbered(sf::Keyboard::Key first, sf::Keyboard::Key last,
			const std::string& prefix, int first_number);

	std::map<sf::Keyboard::Key, std::string> names_;
};

#endif
