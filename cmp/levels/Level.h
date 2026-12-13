#pragma once

#include <vector>
#include "Field.h"
#include "RobotFactory.h"

struct Level {
	explicit Level(int size) : field(size) {}

	Field field;
	Position start{};
	std::vector<Position> enemies;
	std::vector<Position> allies;
	std::vector<RobotFactory> factories;
	int enemyRank = 1;
	int enemySpeed = 3;
};
