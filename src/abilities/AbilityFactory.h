#pragma once

#include <memory>
#include <random>
#include <vector>

#include "Ability.h"
#include "AbilityType.h"

class AbilityFactory {
public:
	std::unique_ptr<Ability> create(AbilityType type) const;
	std::unique_ptr<Ability> createRandomForEnemy(std::mt19937& randomEngine) const;
	std::vector<AbilityType> getAllTypes() const;
};
