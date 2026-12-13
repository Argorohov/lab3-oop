#pragma once

#include "SaveFile.h"
#include "AbilityMenu.h"
#include "ConsoleRenderer.h"
#include "InputHandler.h"

class PlayerTurn {
public:
	PlayerTurn() = default;
	template<class Theme>
	explicit PlayerTurn(const Theme& theme) : renderer(theme) {}
	void run();

private:
	void play(SavedGame game);
	void handleCommand(Command command, GameSession& game);
	void abilityCommand(std::size_t index, GameSession& game);
	void itemCommand(GameSession& game);
	void showState(const GameSession& game) const;
	bool toDirection(Command command, Position& direction) const;

	ConsoleRenderer renderer;
	KeyBindings bindings;
	AbilityMenu abilityMenu{renderer, bindings};
	InputHandler input;
	SaveFile saves;
};
