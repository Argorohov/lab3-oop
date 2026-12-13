#include "Cell.h"

#include <stdexcept>

Cell::Cell(Terrain terrain)
	: terrain(terrain),
	  occupant(nullptr) {
}

Terrain Cell::getTerrain() const {
	return terrain;
}

void Cell::setTerrain(Terrain newTerrain) {
	bool becomesImpassable = newTerrain == Terrain::Wall || newTerrain == Terrain::Factory;
	if (becomesImpassable && isOccupied()) {
		throw std::logic_error("Нельзя сделать клетку непроходимой, пока на ней стоит робот");
	}
	terrain = newTerrain;
	if (becomesImpassable) {
		statusTypes.clear();
	}
}

bool Cell::isPassable() const {
	return terrain != Terrain::Wall && terrain != Terrain::Factory;
}

int Cell::getMoveCost() const {
	switch (terrain) {
		case Terrain::Ice:
			return 1;
		case Terrain::Normal:
			return 2;
		case Terrain::Sand:
			return 3;
		default:
			throw std::logic_error("У непроходимой клетки нет стоимости движения");
	}
}

bool Cell::isOccupied() const {
	return occupant != nullptr;
}

Robot* Cell::getOccupant() const {
	return occupant;
}

void Cell::setOccupant(Robot* robot) {
	if (robot == nullptr) {
		throw std::invalid_argument("Нельзя поставить на клетку пустой указатель");
	}
	if (!isPassable()) {
		throw std::logic_error("Клетка непроходима");
	}
	if (isOccupied()) {
		throw std::logic_error("Клетка уже занята");
	}
	occupant = robot;
}

void Cell::clearOccupant() {
	occupant = nullptr;
}

const std::vector<StatusType>& Cell::getStatusTypes() const {
	return statusTypes;
}

void Cell::addStatusType(StatusType type) {
	if (!isPassable()) {
		throw std::logic_error("Непроходимая клетка не может накладывать статусы");
	}
	if (statusTypes.size() >= MAX_STATUSES) {
		throw std::logic_error("На клетке не может быть больше двух статусов");
	}
	statusTypes.push_back(type);
}

void Cell::removeRandomStatusType(std::mt19937& randomEngine) {
	if (statusTypes.empty()) {
		return;
	}
	std::uniform_int_distribution<std::size_t> distribution(0, statusTypes.size() - 1);
	statusTypes.erase(statusTypes.begin() + distribution(randomEngine));
}
