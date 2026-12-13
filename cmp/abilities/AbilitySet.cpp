#include "AbilitySet.h"

#include <algorithm>
#include <stdexcept>

void AbilitySet::add(std::unique_ptr<Ability> ability) {
	if (!ability) {
		throw std::invalid_argument("Способность не задана");
	}
	if (has(ability->getType())) {
		throw std::logic_error("Такая способность уже есть");
	}
	abilities.push_back(std::move(ability));
}

bool AbilitySet::has(AbilityType type) const {
	return std::any_of(abilities.begin(), abilities.end(), [type](const std::unique_ptr<Ability>& ability) {
		return ability->getType() == type;
	});
}

std::size_t AbilitySet::count() const { return abilities.size(); }

const Ability& AbilitySet::get(std::size_t index) const { return *abilities.at(index); }

void AbilitySet::upgrade(AbilityType type) {
	auto found = std::find_if(abilities.begin(), abilities.end(), [type](const std::unique_ptr<Ability>& ability) {
		return ability->getType() == type;
	});
	if (found == abilities.end()) {
		throw std::logic_error("Такой способности нет");
	}
	(*found)->upgrade();
}

bool AbilitySet::canAfford(int energy) const {
	return std::any_of(abilities.begin(), abilities.end(), [energy](const std::unique_ptr<Ability>& ability) {
		return ability->getEnergyCost() <= energy;
	});
}
