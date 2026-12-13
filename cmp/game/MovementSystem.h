#pragma once

#include <random>

#include "Field.h"
#include "Position.h"
#include "Robot.h"
#include "StatusFactory.h"

class MovementSystem {
public:
	explicit MovementSystem(std::mt19937& randomEngine);

	bool tryMove(Field& field, Robot& robot, const Position& direction, int& remainingSpeed) const;

private:
	void applyCellStatuses(Field& field, Robot& robot, const Position& position) const;

	std::mt19937& randomEngine;
	StatusFactory statusFactory;
};
