#include "EnemyAI.h"

#include <cstdlib>

std::vector<Position> EnemyAI::getPreferredDirections(const Position& enemyPosition, const Position& targetPosition) const {
	int dx = targetPosition.x - enemyPosition.x;
	int dy = targetPosition.y - enemyPosition.y;

	std::vector<Position> horizontal;
	if (dx != 0) {
		horizontal.push_back({dx > 0 ? 1 : -1, 0});
	}
	std::vector<Position> vertical;
	if (dy != 0) {
		vertical.push_back({0, dy > 0 ? 1 : -1});
	}

	std::vector<Position>& first = std::abs(dx) >= std::abs(dy) ? horizontal : vertical;
	std::vector<Position>& second = std::abs(dx) >= std::abs(dy) ? vertical : horizontal;
	first.insert(first.end(), second.begin(), second.end());
	return first;
}

bool EnemyAI::shouldHeal(const Robot& enemy) const {
	return enemy.getHealth() * 2 < enemy.getMaxHealth();
}

std::optional<Position> EnemyAI::chooseTeleportTarget(const Field& field, const Position& from, const Position& playerPosition, int range) const {
	int bestDistance = field.getDistance(from, playerPosition);
	if (bestDistance <= 1) {
		return std::nullopt;
	}
	std::optional<Position> best;
	for (const Position& position : field.getPositionsInRadius(from, range)) {
		int distance = field.getDistance(position, playerPosition);
		if (field.isFree(position) && distance < bestDistance) {
			best = position;
			bestDistance = distance;
		}
	}
	return best;
}
