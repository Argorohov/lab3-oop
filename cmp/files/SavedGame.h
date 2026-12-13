#pragma once

#include <memory>
#include <string>
#include "Command.h"
#include "GameSession.h"

struct SavedGame {
	enum class Mode { Fixed = 1, Random, Endless };
	Mode mode;
	std::string fixedMaps;
	std::unique_ptr<GameSession> session;
	Command pending = Command::Unknown;
};
