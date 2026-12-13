#include "RobotFactory.h"

#include <stdexcept>

RobotFactory::RobotFactory(const Position& topLeft, int period)
	: topLeft(topLeft),
	  period(period),
	  turnsPassed(0) {
	if (period < 1) {
		throw std::invalid_argument("Период завода должен быть не меньше 1");
	}
}

bool RobotFactory::advanceTurn() {
	++turnsPassed;
	if (turnsPassed < period) {
		return false;
	}
	turnsPassed = 0;
	return true;
}

std::vector<Position> RobotFactory::getOccupiedPositions() const {
	std::vector<Position> result;
	for (int dy = 0; dy < SIZE; ++dy) {
		for (int dx = 0; dx < SIZE; ++dx) {
			result.push_back({topLeft.x + dx, topLeft.y + dy});
		}
	}
	return result;
}

std::vector<Position> RobotFactory::getAdjacentPositions() const {
	std::vector<Position> result;
	for (int dy = -1; dy <= SIZE; ++dy) {
		for (int dx = -1; dx <= SIZE; ++dx) {
			bool isInside = dx >= 0 && dx < SIZE && dy >= 0 && dy < SIZE;
			if (!isInside) {
				result.push_back({topLeft.x + dx, topLeft.y + dy});
			}
		}
	}
	return result;
}
