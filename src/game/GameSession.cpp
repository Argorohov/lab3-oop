#include "EventLog.h"
#include "GameSession.h"

#include <algorithm>
#include <string>

#include <stdexcept>

GameSession::GameSession()
	: randomEngine(std::random_device{}()),
	  field(Field::MIN_SIZE), player(PLAYER_SPEED),
	  movement(randomEngine), enemyTurn(randomEngine), state(State::Running) {}

void GameSession::enterLevel(Level level) {
	field = std::move(level.field);
	robots.clear();
	factories = std::move(level.factories);
	enemyRank = level.enemyRank;
	enemySpeed = level.enemySpeed;
	field.placeRobot(player, level.start);
	for (Position position : level.enemies) {
		spawnRobot(Belonging::Enemy, position);
	}
	for (Position position : level.allies) {
		spawnRobot(Belonging::Ally, position);
	}
	player.beginLevel();
	movePoints = player.getSpeed();
	++levelNumber;
	if (levelNumber > 1) EventLog::instance().write(EventLog::Category::Game, "Переход на уровень " + std::to_string(levelNumber));
}

void GameSession::spawnRobot(Belonging belonging, const Position& position) {
	const bool enemy = belonging == Belonging::Enemy;
	auto robot = std::make_unique<Robot>(belonging, enemy ? enemySpeed : 0, enemy ? enemyRank : 1);
	if (enemy) {
		robot->addAbility(abilityFactory.createRandomForEnemy(randomEngine));
	}
	robots.push_back(std::move(robot));
	field.placeRobot(*robots.back(), position);
}

void GameSession::chooseStartingAbility(AbilityType type) {
	if (player.getAbilityCount() != 0) {
		throw std::logic_error("Начальная способность уже выбрана");
	}
	player.addAbility(abilityFactory.create(type));
}

void GameSession::chooseReward(const std::optional<AbilityChoice>& choice) {
	if (player.getPendingRankUpChoices() == 0) {
		throw std::logic_error("Нет награды для выбора");
	}
	if (choice && choice->kind == AbilityChoice::Kind::Learn) {
		player.addAbility(abilityFactory.create(choice->type));
	} else if (choice) {
		player.upgradeAbility(choice->type);
	}
	player.completeRankUpChoice();
}

bool GameSession::move(Position direction) {
	bool moved = movement.tryMove(field, player, direction, movePoints);
	afterAction();
	return moved;
}

AbilityUseResult GameSession::useAbility(std::size_t index, Position target) {
	auto result = player.useAbility(index, field, target);
	afterAction();
	return result;
}

void GameSession::useItem(std::size_t index) {
	EventLog::instance().write(EventLog::Category::Game, "Игрок использует " + player.getItem(index).getName());
	player.useItem(index);
	afterAction();
}

void GameSession::afterAction() {
	removeDeadRobots();
	if (!player.canMove()) {
		movePoints = 0;
	}
	updateState();
}

bool GameSession::isTurnExhausted() const {
	return movePoints == 0 && !player.canAffordAnyAbility() && player.getItemCount() == 0;
}

void GameSession::endTurn() {
	if (state != State::Running) {
		return;
	}
	EventLog::instance().write(EventLog::Category::Game, "Игрок завершил ход");
	enemyTurn.execute(field, robots, player);
	removeDeadRobots();
	updateFactories();
	finishTurn();
	movePoints = player.canMove() ? player.getSpeed() : 0;
}

void GameSession::updateFactories() {
	for (RobotFactory& factory : factories) {
		if (!factory.advanceTurn()) {
			continue;
		}
		std::vector<Position> adjacent = factory.getAdjacentPositions();
		std::shuffle(adjacent.begin(), adjacent.end(), randomEngine);
		auto freePosition = std::find_if(adjacent.begin(), adjacent.end(),
			[this](const Position& position) { return field.isFree(position); });
		if (freePosition != adjacent.end()) {
			spawnRobot(Belonging::Enemy, *freePosition);
		}
	}
}

void GameSession::finishTurn() {
	player.restoreEnergy(ENERGY_PER_TURN);
	player.updateStatuses();
	for (const auto& robot : robots) {
		robot->restoreEnergy(ENERGY_PER_TURN);
		robot->updateStatuses();
	}
	removeDeadRobots();
	updateState();
}

void GameSession::removeDeadRobots() {
	field.removeDeadRobots();
	robots.erase(std::remove_if(robots.begin(), robots.end(),
		[](const std::unique_ptr<Robot>& robot) { return !robot->isAlive(); }), robots.end());
}

void GameSession::updateState() {
	if (!player.isAlive()) {
		state = State::Defeat;
	} else if (field.countAliveRobots(Belonging::Enemy) == 0 && !advanceLevel()) {
		state = State::Victory;
	}
}
