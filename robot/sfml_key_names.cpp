#include "sfml_key_names.h"

SfmlKeyNames::SfmlKeyNames() {
	using Key = sf::Keyboard::Key;
	AddRange(Key::A, Key::Z, 'A');
	AddRange(Key::Num0, Key::Num9, '0');
	AddNumbered(Key::Numpad0, Key::Numpad9, "Numpad", 0);
	AddNumbered(Key::F1, Key::F12, "F", 1);
	names_[Key::Escape] = "Escape";
	names_[Key::Space] = "Space";
	names_[Key::Enter] = "Enter";
	names_[Key::Tab] = "Tab";
	names_[Key::Backspace] = "Backspace";
	names_[Key::Up] = "Up";
	names_[Key::Down] = "Down";
	names_[Key::Left] = "Left";
	names_[Key::Right] = "Right";
}

std::optional<std::string> SfmlKeyNames::NameOf(sf::Keyboard::Key key) const {
	const auto found = names_.find(key);
	if (found == names_.end()) {
		return std::nullopt;
	}
	return found->second;
}

std::set<std::string> SfmlKeyNames::AllNames() const {
	std::set<std::string> names;
	for (const auto& [key, name] : names_) {
		names.insert(name);
	}
	return names;
}

void SfmlKeyNames::AddRange(sf::Keyboard::Key first, sf::Keyboard::Key last,
		char first_name) {
	for (int value = static_cast<int>(first); value <= static_cast<int>(last);
			++value) {
		const char name =
				static_cast<char>(first_name + value - static_cast<int>(first));
		names_[static_cast<sf::Keyboard::Key>(value)] = std::string(1, name);
	}
}

void SfmlKeyNames::AddNumbered(sf::Keyboard::Key first, sf::Keyboard::Key last,
		const std::string& prefix, int first_number) {
	for (int value = static_cast<int>(first); value <= static_cast<int>(last);
			++value) {
		const int number = first_number + value - static_cast<int>(first);
		names_[static_cast<sf::Keyboard::Key>(value)] =
				prefix + std::to_string(number);
	}
}
