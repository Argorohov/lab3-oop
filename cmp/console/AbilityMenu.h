#pragma once

#include <optional>
#include <string>
#include <vector>

#include "AbilityChoice.h"
#include "AbilityFactory.h"
#include "AbilityType.h"
#include "ConsoleRenderer.h"
#include "InputHandler.h"
#include "Robot.h"

class AbilityMenu {
public:
	explicit AbilityMenu(const ConsoleRenderer& renderer, const KeyBindings& bindings);

	AbilityType chooseStartingAbility() const;
	std::optional<AbilityChoice> chooseRankUpReward(const Robot& player) const;

private:
	std::size_t chooseOption(const std::string& title, const std::vector<std::string>& options) const;

	const ConsoleRenderer& renderer;
	const KeyBindings& bindings;
	InputHandler input;
	AbilityFactory abilityFactory;
};
