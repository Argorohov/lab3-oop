#pragma once

#include "RandomLevelGenerator.h"

class EndlessLevels : public RandomLevelGenerator {
public:
	bool hasNext(int) const { return true; }
};
