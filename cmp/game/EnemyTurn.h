#pragma once

#include <memory>
#include <random>
#include <vector>

#include "EnemyAI.h"
#include "Field.h"
#include "MovementSystem.h"
#include "Robot.h"

class EnemyTurn {
public:
	explicit EnemyTurn(std::mt19937& randomEngine);

	void execute(Field& field, const std::vector<std::unique_ptr<Robot>>& robots, const Robot& player) const;

private:
	void useAbilities(Field& field, Robot& enemy, const Robot& player) const;
	bool tryUseAbility(Field& field, Robot& enemy, std::size_t abilityIndex, const Robot& player) const;
	void moveEnemy(Field& field, Robot& enemy, const Robot& player) const;

	MovementSystem movement;
	EnemyAI enemyAI;
};
