#include "AttackBoostStatus.h"

#include <stdexcept>

AttackBoostStatus::AttackBoostStatus(int bonus, int turns) : bonus(bonus), turnsLeft(turns) {
	if (bonus < 1 || turns < 1) {
		throw std::invalid_argument("Усиление атаки должно давать бонус хотя бы на один ход");
	}
}

StatusType AttackBoostStatus::getType() const { return StatusType::AttackBoost; }

std::string AttackBoostStatus::getDescription() const {
	return "Усиление атаки (+" + std::to_string(bonus) + ", ходов: " + std::to_string(turnsLeft) + ")";
}

int AttackBoostStatus::getAmount() const { return turnsLeft; }

void AttackBoostStatus::extend(int amount) { turnsLeft += amount; }

int AttackBoostStatus::getAttackBonus() const { return bonus; }

void AttackBoostStatus::advanceTurn() { --turnsLeft; }

bool AttackBoostStatus::isExpired() const { return turnsLeft <= 0; }
