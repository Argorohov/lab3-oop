#include "SlowStatus.h"

#include <stdexcept>

SlowStatus::SlowStatus(int turns) : turnsLeft(turns) {
	if (turns < 1) {
		throw std::invalid_argument("Замедление должно длиться хотя бы один ход");
	}
}

StatusType SlowStatus::getType() const { return StatusType::Slow; }

std::string SlowStatus::getDescription() const {
	return "Замедление (ходов: " + std::to_string(turnsLeft) + ")";
}

int SlowStatus::getAmount() const { return turnsLeft; }

void SlowStatus::extend(int amount) { turnsLeft += amount; }

bool SlowStatus::blocksMovement() const { return true; }

void SlowStatus::advanceTurn() { --turnsLeft; }

bool SlowStatus::isExpired() const { return turnsLeft <= 0; }
