#pragma once

#include <optional>
#include <vector>

#include "Field.h"
#include "Position.h"
#include "Robot.h"

class EnemyAI {
public:
	std::vector<Position> getPreferredDirections(const Position& enemyPosition, const Position& targetPosition) const;
	bool shouldHeal(const Robot& enemy) const;
	std::optional<Position> chooseTeleportTarget(const Field& field, const Position& from, const Position& playerPosition, int range) const;
};
