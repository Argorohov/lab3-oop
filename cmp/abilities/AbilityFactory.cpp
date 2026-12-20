#include "AbilityFactory.h"

#include <iterator>
#include <stdexcept>

#include "AreaStrikeAbility.h"
#include "HealAbility.h"
#include "RangedStrikeAbility.h"
#include "TeleportAbility.h"

std::unique_ptr<Ability> AbilityFactory::create(AbilityType type) const {
	switch (type) {
		case AbilityType::AreaStrike: return std::make_unique<AreaStrikeAbility>();
		case AbilityType::RangedStrike: return std::make_unique<RangedStrikeAbility>();
		case AbilityType::Heal: return std::make_unique<HealAbility>();
		case AbilityType::Teleport: return std::make_unique<TeleportAbility>();
	}
	throw std::invalid_argument("Неизвестный тип способности");
}

std::unique_ptr<Ability> AbilityFactory::createRandomForEnemy(std::mt19937& randomEngine) const {
	const AbilityType enemyTypes[] = {AbilityType::Heal, AbilityType::Teleport};
	std::uniform_int_distribution<std::size_t> distribution(0, std::size(enemyTypes) - 1);
	return create(enemyTypes[distribution(randomEngine)]);
}

std::vector<AbilityType> AbilityFactory::getAllTypes() const {
	return {AbilityType::AreaStrike, AbilityType::RangedStrike, AbilityType::Heal, AbilityType::Teleport};
}
