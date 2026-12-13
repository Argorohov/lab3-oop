#pragma once

#include <memory>
#include <vector>

#include "Ability.h"
#include "AbilityType.h"

class AbilitySet {
public:
	void add(std::unique_ptr<Ability> ability);
	bool has(AbilityType type) const;
	std::size_t count() const;
	const Ability& get(std::size_t index) const;
	void upgrade(AbilityType type);
	bool canAfford(int energy) const;

private:
	std::vector<std::unique_ptr<Ability>> abilities;
};
