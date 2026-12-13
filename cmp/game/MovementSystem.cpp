#include "EventLog.h"
#include "MovementSystem.h"

MovementSystem::MovementSystem(std::mt19937& randomEngine)
	: randomEngine(randomEngine) {
}

bool MovementSystem::tryMove(Field& field, Robot& robot, const Position& direction, int& remainingSpeed) const {
	if (!robot.canMove()) {
		EventLog::instance().write(EventLog::Category::GameError, robot.getSideName() + ": движение заблокировано статусом");
		return false;
	}
	Position start = field.getPosition(robot);
	Position target = {start.x + direction.x, start.y + direction.y};
	const auto action = robot.getSideName() + " " + start.toString() + " -> " + target.toString();
	if (!field.isInside(target) || !field.getCell(target).isPassable()) {
		EventLog::instance().write(EventLog::Category::GameError, action +
			(field.isInside(target) ? ": непроходимая клетка" : ": выход за границу"));
		return false;
	}
	const Cell& cell = field.getCell(target);
	if (remainingSpeed < cell.getMoveCost()) {
		EventLog::instance().write(EventLog::Category::GameError, action + ": недостаточно очков движения");
		return false;
	}
	if (cell.isOccupied()) {
		bool interacted = robot.interactWith(*cell.getOccupant());
		if (interacted) {
			remainingSpeed = 0;
			EventLog::instance().write(EventLog::Category::Game, action + ": взаимодействие с роботом");
		}
		return interacted;
	}
	remainingSpeed -= cell.getMoveCost();
	field.moveRobot(robot, target);
	EventLog::instance().write(EventLog::Category::Game, action + ": перемещение");
	applyCellStatuses(field, robot, target);
	return true;
}

void MovementSystem::applyCellStatuses(Field& field, Robot& robot, const Position& position) const {
	for (StatusType type : field.getCell(position).getStatusTypes()) {
		robot.addStatus(statusFactory.createForCell(type, randomEngine));
	}
	field.removeRandomCellStatus(position, randomEngine);
}
