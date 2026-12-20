#include "ShieldStatus.h"

#include <algorithm>
#include <stdexcept>

ShieldStatus::ShieldStatus(int strength) : strength(strength) {
	if (strength < 1) {
		throw std::invalid_argument("Щит должен блокировать хотя бы одну единицу урона");
	}
}

StatusType ShieldStatus::getType() const { return StatusType::Shield; }

std::string ShieldStatus::getDescription() const {
	return "Щит (блокирует урона: " + std::to_string(strength) + ")";
}

int ShieldStatus::getAmount() const { return strength; }

void ShieldStatus::extend(int amount) { strength += amount; }

int ShieldStatus::absorbDamage(int damage) {
	int blocked = std::min(damage, strength);
	strength -= blocked;
	return damage - blocked;
}

bool ShieldStatus::isExpired() const { return strength <= 0; }
