#include "TeleportAbility.h"

#include <stdexcept>

#include "Field.h"
#include "Robot.h"

AbilityType TeleportAbility::getType() const { return AbilityType::Teleport; }

std::string TeleportAbility::getName() const { return "Телепортация"; }

std::string TeleportAbility::getDescription() const {
	return getName() + ": перемещение на свободную клетку в радиусе " + std::to_string(RANGE) + " (энергия " + std::to_string(getEnergyCost()) + ")";
}

int TeleportAbility::getEnergyCost() const { return BASE_ENERGY_COST - upgradeCount; }

int TeleportAbility::getRange() const { return RANGE; }

bool TeleportAbility::use(Robot& user, Field& field, const Position& target) const {
	if (!field.isFree(target) || field.getDistance(field.getPosition(user), target) > RANGE) {
		return false;
	}
	field.moveRobot(user, target);
	return true;
}

bool TeleportAbility::canUpgrade() const { return upgradeCount < MAX_UPGRADES; }

std::string TeleportAbility::getUpgradeDescription() const {
	return "стоимость энергии " + std::to_string(getEnergyCost()) + " -> " + std::to_string(getEnergyCost() - 1);
}

void TeleportAbility::upgrade() {
	if (!canUpgrade()) {
		throw std::logic_error("Способность уже улучшена до максимума");
	}
	++upgradeCount;
}
