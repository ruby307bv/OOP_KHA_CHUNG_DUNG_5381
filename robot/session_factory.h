#ifndef ROBOT_LAB_SESSION_FACTORY_H_
#define ROBOT_LAB_SESSION_FACTORY_H_

#include <memory>
#include <string>

#include "game_session.h"
#include "game_settings.h"

class SessionFactory {
public:
	static constexpr int kRandomLevelCount = 3;

	explicit SessionFactory(const std::string& levels_path);

	std::unique_ptr<GameSession> Create(const GameSettings& settings) const;

private:
	std::string levels_path_;
};

#endif
