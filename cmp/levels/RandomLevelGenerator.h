#pragma once

#include <random>
#include "Level.h"

class RandomLevelGenerator {
public:
	Level create(int number, std::mt19937& engine) const;
};
