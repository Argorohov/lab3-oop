#pragma once

#include <random>

#include "Field.h"
#include "RobotFactory.h"

class FieldGenerator {
public:
	void generateTerrain(Field& field, std::mt19937& randomEngine) const;
	RobotFactory placeFactory(Field& field, int period, std::mt19937& randomEngine) const;
	void generateCellStatuses(Field& field, std::mt19937& randomEngine, int levelNumber) const;

private:
	static constexpr int WALL_PERCENT = 15;
	static constexpr int SAND_PERCENT = 10;
	static constexpr int ICE_PERCENT = 10;
};
