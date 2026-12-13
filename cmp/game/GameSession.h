#pragma once

#include <memory>
#include <optional>
#include <random>
#include <vector>

#include "AbilityFactory.h"
#include "EnemyTurn.h"
#include "Field.h"
#include "Level.h"
#include "MovementSystem.h"
#include "AbilityChoice.h"
#include "PlayerRobot.h"
#include "RobotFactory.h"

class GameSession {
public:
	virtual ~GameSession() = default;
	GameSession(const GameSession&) = delete;
	GameSession& operator=(const GameSession&) = delete;
	int getLevelNumber() const { return levelNumber; }

	enum class State {
		Running,
		Victory,
		Defeat
	};

	State getState() const { return state; }
	const Field& getField() const { return field; }
	const PlayerRobot& getPlayer() const { return player; }
	int getMovePoints() const { return movePoints; }

	void chooseStartingAbility(AbilityType type);
	void chooseReward(const std::optional<AbilityChoice>& choice);
	bool move(Position direction);
	AbilityUseResult useAbility(std::size_t index, Position target);
	void useItem(std::size_t index);
	void endTurn();
	bool isTurnExhausted() const;

protected:
	GameSession();
	void enterLevel(Level level);
	std::mt19937 randomEngine;

private:
	friend class SaveFile;
	virtual bool advanceLevel() = 0;
	void afterAction();
	static constexpr int ENERGY_PER_TURN = 1;
	static constexpr int PLAYER_SPEED = 4;
	void spawnRobot(Belonging belonging, const Position& position);

	void updateFactories();
	void finishTurn();
	void removeDeadRobots();
	void updateState();

	Field field;
	PlayerRobot player;
	std::vector<std::unique_ptr<Robot>> robots;
	std::vector<RobotFactory> factories;
	int levelNumber = 0;
	int enemyRank = 1;
	int enemySpeed = 3;
	AbilityFactory abilityFactory;
	MovementSystem movement;
	int movePoints = PLAYER_SPEED;
	EnemyTurn enemyTurn;
	State state;
};
