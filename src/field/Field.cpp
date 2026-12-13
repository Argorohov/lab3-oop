#include "Field.h"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

#include "Robot.h"

Field::Field(int size)
	: size(size) {
	if (size < MIN_SIZE || size > MAX_SIZE) {
		throw std::invalid_argument("Размер поля вне допустимых границ");
	}
	cells.assign(size, std::vector<Cell>(size));
}

int Field::getSize() const {
	return size;
}

bool Field::isInside(const Position& position) const {
	return position.x >= 0 && position.x < size && position.y >= 0 && position.y < size;
}

void Field::checkInside(const Position& position) const {
	if (!isInside(position)) {
		throw std::out_of_range("Позиция вне поля");
	}
}

const Cell& Field::getCell(const Position& position) const {
	checkInside(position);
	return cells[position.y][position.x];
}

Cell& Field::getMutableCell(const Position& position) {
	checkInside(position);
	return cells[position.y][position.x];
}

Position Field::getPosition(const Robot& robot) const {
	auto found = robotPositions.find(&robot);
	if (found == robotPositions.end()) {
		throw std::out_of_range("Робот не стоит на поле");
	}
	return found->second;
}

bool Field::isFree(const Position& position) const {
	return isInside(position) && getCell(position).isPassable() && !getCell(position).isOccupied();
}

void Field::setTerrain(const Position& position, Terrain terrain) {
	getMutableCell(position).setTerrain(terrain);
}

std::vector<Position> Field::getFreePositions() const {
	std::vector<Position> result;
	for (int y = 0; y < size; ++y) {
		for (int x = 0; x < size; ++x) {
			if (isFree({x, y})) {
				result.push_back({x, y});
			}
		}
	}
	return result;
}

void Field::placeRobot(Robot& robot, const Position& position) {
	if (robotPositions.count(&robot) > 0) {
		throw std::logic_error("Робот уже стоит на поле");
	}
	getMutableCell(position).setOccupant(&robot);
	robotPositions[&robot] = position;
}

void Field::moveRobot(Robot& robot, const Position& target) {
	Position current = getPosition(robot);
	getMutableCell(target).setOccupant(&robot);
	getMutableCell(current).clearOccupant();
	robotPositions[&robot] = target;
}

void Field::removeRobot(const Robot& robot) {
	getMutableCell(getPosition(robot)).clearOccupant();
	robotPositions.erase(&robot);
}

int Field::getDistance(const Position& first, const Position& second) const {
	return std::max(std::abs(first.x - second.x), std::abs(first.y - second.y));
}

std::vector<Position> Field::getPositionsInRadius(const Position& center, int radius) const {
	if (radius < 0) {
		throw std::invalid_argument("Радиус не может быть отрицательным");
	}
	std::vector<Position> positions;
	for (int dy = -radius; dy <= radius; ++dy) {
		for (int dx = -radius; dx <= radius; ++dx) {
			Position position = {center.x + dx, center.y + dy};
			if ((dx != 0 || dy != 0) && isInside(position)) {
				positions.push_back(position);
			}
		}
	}
	return positions;
}

int Field::countAliveRobots(Belonging belonging) const {
	return std::count_if(robotPositions.begin(), robotPositions.end(), [belonging](const auto& entry) {
		return entry.first->isAlive() && entry.first->getBelonging() == belonging;
	});
}

void Field::removeDeadRobots() {
	std::vector<const Robot*> dead;
	for (const auto& entry : robotPositions) {
		if (!entry.first->isAlive() && entry.first->getBelonging() != Belonging::Player) {
			dead.push_back(entry.first);
		}
	}
	for (const Robot* robot : dead) {
		removeRobot(*robot);
	}
}

void Field::addCellStatus(const Position& position, StatusType type) {
	getMutableCell(position).addStatusType(type);
}

void Field::removeRandomCellStatus(const Position& position, std::mt19937& randomEngine) {
	getMutableCell(position).removeRandomStatusType(randomEngine);
}
