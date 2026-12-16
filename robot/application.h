#ifndef ROBOT_LAB_APPLICATION_H_
#define ROBOT_LAB_APPLICATION_H_

#include <vector>

#include "player_command.h"
#include "player_command_type.h"
#include "program.h"

template <typename InputSystem, typename RenderSystem>
class Application {
public:
	Application(Program& program, InputSystem& input, RenderSystem& renderer)
			: program_(program), input_(input), renderer_(renderer) {
	}

	void Run() {
		while (program_.IsRunning()) {
			const std::vector<PlayerCommand> commands = input_.PollCommands();
			for (const PlayerCommand& command : commands) {
				if (command.type() == PlayerCommandType::kSwitchView) {
					renderer_.NextViewMode();
				} else {
					program_.Handle(command);
				}
			}
			renderer_.Render(program_);
		}
	}

private:
	Program& program_;
	InputSystem& input_;
	RenderSystem& renderer_;
};

#endif
