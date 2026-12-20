#include "BurnStatus.h"

#include <stdexcept>

BurnStatus::BurnStatus(int turns) : turnsLeft(turns) {
	if (turns < 1) {
		throw std::invalid_argument("Горение должно длиться хотя бы один ход");
	}
}

StatusType BurnStatus::getType() const { return StatusType::Burn; }

std::string BurnStatus::getDescription() const {
	return "Горение (ходов: " + std::to_string(turnsLeft) + ", урон за ход: " + std::to_string(DAMAGE_PER_TURN) + ")";
}

int BurnStatus::getAmount() const { return turnsLeft; }

void BurnStatus::extend(int amount) { turnsLeft += amount; }

int BurnStatus::getTurnDamage() const { return DAMAGE_PER_TURN; }

void BurnStatus::advanceTurn() { --turnsLeft; }

bool BurnStatus::isExpired() const { return turnsLeft <= 0; }
