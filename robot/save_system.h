#ifndef ROBOT_LAB_SAVE_SYSTEM_H_
#define ROBOT_LAB_SAVE_SYSTEM_H_

#include <optional>
#include <string>

#include "level_codec.h"
#include "loaded_game.h"

class GameSession;
class TokenReader;

class SaveSystem {
public:
	explicit SaveSystem(const std::string& path);

	const std::string& path() const;

	std::optional<std::string> Save(const GameSession& session) const;

	std::optional<LoadedGame> Load(std::string& error) const;

private:
	static constexpr const char* kHeader = "ROBOT_SAVE";
	static constexpr int kVersion = 1;
	static constexpr int kMaxLevelIndex = 100000;

	LoadedGame Read(TokenReader& reader) const;
	GameSettings ReadSettings(TokenReader& reader) const;

	std::string path_;
	LevelCodec level_codec_;
};

#endif
