#pragma once

#include "RandomLevelGenerator.h"

template<int Count>
class RandomLevels : public RandomLevelGenerator {
	static_assert(Count > 0, "Кампания должна содержать уровни");
public:
	bool hasNext(int number) const { return number < Count; }
};
