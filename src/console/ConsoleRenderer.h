#pragma once

#include <string>
#include <vector>

#include "DisplayMode.h"
#include "StandardTheme.h"
#include "Field.h"
#include "PlayerRobot.h"

class ConsoleRenderer {
public:
	ConsoleRenderer() : ConsoleRenderer(StandardTheme{}) {}

	template<class Theme>
	explicit ConsoleRenderer(const Theme& theme) : palette(theme.palette()) { initializeConsole(); }

	void render(const Field& field) const;
	void switchMode();
	std::string getModeName() const;
	void renderStatus(const Robot& player, int enemiesLeft, int movePoints) const;
	void renderAbilities(const Robot& robot) const;
	void renderStatuses(const Robot& robot) const;
	void renderInventory(const PlayerRobot& robot) const;
	void renderOptions(const std::string& title, const std::vector<std::string>& options) const;
	void renderMessage(const std::string& message) const;

private:
	void initializeConsole();
	FieldPalette palette;
	DisplayMode mode = DisplayMode::Standard;
};
