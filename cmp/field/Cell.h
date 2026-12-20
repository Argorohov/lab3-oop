#pragma once

#include <random>
#include <vector>

#include "StatusType.h"
#include "Terrain.h"

class Robot;

class Cell {
public:
	static constexpr std::size_t MAX_STATUSES = 2;

	explicit Cell(Terrain terrain = Terrain::Normal);

	Terrain getTerrain() const;
	void setTerrain(Terrain newTerrain);
	bool isPassable() const;
	int getMoveCost() const;

	bool isOccupied() const;
	Robot* getOccupant() const;
	void setOccupant(Robot* robot);
	void clearOccupant();

	const std::vector<StatusType>& getStatusTypes() const;
	void addStatusType(StatusType type);
	void removeRandomStatusType(std::mt19937& randomEngine);

private:
	Terrain terrain;
	Robot* occupant;
	std::vector<StatusType> statusTypes;
};
