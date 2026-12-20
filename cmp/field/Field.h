#pragma once

#include <random>
#include <unordered_map>
#include <vector>

#include "Belonging.h"
#include "Cell.h"
#include "Position.h"
#include "StatusType.h"

class Robot;

class Field {
public:
	static constexpr int MIN_SIZE = 10;
	static constexpr int MAX_SIZE = 25;

	explicit Field(int size);

	int getSize() const;
	bool isInside(const Position& position) const;
	bool isFree(const Position& position) const;
	const Cell& getCell(const Position& position) const;
	Position getPosition(const Robot& robot) const;
	int getDistance(const Position& first, const Position& second) const;
	std::vector<Position> getPositionsInRadius(const Position& center, int radius) const;
	int countAliveRobots(Belonging belonging) const;
	void setTerrain(const Position& position, Terrain terrain);
	std::vector<Position> getFreePositions() const;

	void placeRobot(Robot& robot, const Position& position);
	void moveRobot(Robot& robot, const Position& target);
	void removeRobot(const Robot& robot);
	void removeDeadRobots();

	void addCellStatus(const Position& position, StatusType type);
	void removeRandomCellStatus(const Position& position, std::mt19937& randomEngine);

private:
	void checkInside(const Position& position) const;
	Cell& getMutableCell(const Position& position);

	int size;
	std::vector<std::vector<Cell>> cells;
	std::unordered_map<const Robot*, Position> robotPositions;
};
