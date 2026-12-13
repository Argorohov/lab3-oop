#pragma once

#include <vector>

#include "Position.h"

class RobotFactory {
public:
	RobotFactory(const Position& topLeft, int period);

	bool advanceTurn();
	std::vector<Position> getOccupiedPositions() const;
	std::vector<Position> getAdjacentPositions() const;

private:
	friend class SaveFile;
	static constexpr int SIZE = 2;

	Position topLeft;
	int period;
	int turnsPassed;
};
