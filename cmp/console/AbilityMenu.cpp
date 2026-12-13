#include "AbilityMenu.h"

AbilityMenu::AbilityMenu(const ConsoleRenderer& renderer, const KeyBindings& bindings)
	: renderer(renderer), bindings(bindings) {
}

AbilityType AbilityMenu::chooseStartingAbility() const {
	std::vector<AbilityType> types = abilityFactory.getAllTypes();
	std::vector<std::string> options;
	for (AbilityType type : types) {
		options.push_back(abilityFactory.create(type)->getDescription());
	}
	return types[chooseOption("Выберите начальную способность:", options)];
}

std::optional<AbilityChoice> AbilityMenu::chooseRankUpReward(const Robot& player) const {
	std::vector<AbilityChoice> choices;
	std::vector<std::string> options;
	for (AbilityType type : abilityFactory.getAllTypes()) {
		if (!player.hasAbility(type)) {
			choices.push_back({AbilityChoice::Kind::Learn, type});
			options.push_back("Получить: " + abilityFactory.create(type)->getDescription());
		}
	}
	for (std::size_t i = 0; i < player.getAbilityCount(); ++i) {
		const Ability& ability = player.getAbility(i);
		if (ability.canUpgrade()) {
			choices.push_back({AbilityChoice::Kind::Upgrade, ability.getType()});
			options.push_back("Улучшить " + ability.getName() + ": " + ability.getUpgradeDescription());
		}
	}
	if (options.empty()) {
		renderer.renderMessage("Новый ранг! Доступных наград больше нет");
		return std::nullopt;
	}
	return choices[chooseOption("Новый ранг! Выберите награду:", options)];
}

std::size_t AbilityMenu::chooseOption(const std::string& title, const std::vector<std::string>& options) const {
	renderer.renderOptions(title, options);
	while (true) {
		std::optional<std::size_t> number = input.readNumber(&bindings);
		if (number && *number >= 1 && *number <= options.size()) {
			return *number - 1;
		}
		if (input.isInputClosed()) {
			return 0;
		}
		renderer.renderMessage("Введите число от 1 до " + std::to_string(options.size()));
	}
}
