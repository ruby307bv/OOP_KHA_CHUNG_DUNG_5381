#include "save_system.h"

#include <cstdio>
#include <exception>
#include <fstream>
#include <sstream>
#include <vector>

#include "difficulty.h"
#include "game_session.h"
#include "game_state.h"
#include "token_reader.h"

SaveSystem::SaveSystem(const std::string& path) : path_(path) {
}

const std::string& SaveSystem::path() const {
	return path_;
}

std::optional<std::string> SaveSystem::Save(const GameSession& session) const {
	if (!session.CanSave()) {
		return "The game can only be saved while you can act.";
	}
	const GameSettings& settings = session.settings();
	const Difficulty& difficulty = settings.difficulty();
	std::ostringstream text;
	text << kHeader << ' ' << kVersion << '\n';
	text << "mode " << static_cast<int>(settings.mode()) << " difficulty "
			<< static_cast<int>(difficulty.level()) << " modifiers "
			<< difficulty.modifiers().size();
	for (DifficultyModifier modifier : difficulty.modifiers()) {
		text << ' ' << static_cast<int>(modifier);
	}
	text << " seed " << settings.seed() << '\n';
	text << "level " << session.level_index() << '\n';
	level_codec_.Write(session.level(), text);

	const std::string temporary = path_ + ".tmp";
	{
		std::ofstream file(temporary);
		if (!file || !(file << text.str())) {
			return "Cannot write the save file '" + path_ + "'.";
		}
	}
	std::remove(path_.c_str());
	if (std::rename(temporary.c_str(), path_.c_str()) != 0) {
		return "Cannot write the save file '" + path_ + "'.";
	}
	return std::nullopt;
}

std::optional<LoadedGame> SaveSystem::Load(std::string& error) const {
	std::ifstream file(path_);
	if (!file) {
		error = "There is no save file '" + path_ + "'.";
		return std::nullopt;
	}
	try {
		TokenReader reader(file);
		LoadedGame loaded = Read(reader);
		std::string extra;
		if (file >> extra) {
			throw std::runtime_error("unexpected data at the end");
		}
		return loaded;
	} catch (const std::exception& failure) {
		error = "The save file is damaged (" + std::string(failure.what()) +
				"). Nothing was loaded.";
		return std::nullopt;
	}
}

LoadedGame SaveSystem::Read(TokenReader& reader) const {
	reader.Expect(kHeader);
	if (reader.ReadInt(0, kMaxLevelIndex) != kVersion) {
		throw std::runtime_error("unsupported save version");
	}
	const GameSettings settings = ReadSettings(reader);
	reader.Expect("level");
	const int level_index = reader.ReadInt(0, kMaxLevelIndex);
	std::unique_ptr<Level> level = level_codec_.Read(reader, settings.difficulty());
	return LoadedGame(settings, level_index, std::move(level));
}

GameSettings SaveSystem::ReadSettings(TokenReader& reader) const {
	reader.Expect("mode");
	const GameMode mode = static_cast<GameMode>(
			reader.ReadInt(0, static_cast<int>(GameMode::kEndless)));
	reader.Expect("difficulty");
	const DifficultyLevel level = static_cast<DifficultyLevel>(
			reader.ReadInt(0, static_cast<int>(DifficultyLevel::kHard)));
	reader.Expect("modifiers");
	const int last_modifier =
			static_cast<int>(DifficultyModifier::kNoAbilityUpgrades);
	const int count = reader.ReadInt(0, last_modifier + 1);
	std::vector<DifficultyModifier> modifiers;
	for (int index = 0; index < count; ++index) {
		modifiers.push_back(
				static_cast<DifficultyModifier>(reader.ReadInt(0, last_modifier)));
	}
	reader.Expect("seed");
	const unsigned int seed = reader.ReadUnsigned();
	return GameSettings(mode, Difficulty(level, modifiers), seed);
}
