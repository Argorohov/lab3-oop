#include "AreaStrikeAbility.h"

#include <stdexcept>

#include "Field.h"
#include "Robot.h"

AbilityType AreaStrikeAbility::getType() const { return AbilityType::AreaStrike; }

std::string AreaStrikeAbility::getName() const { return "Удар вокруг"; }

std::string AreaStrikeAbility::getDescription() const {
	return getName() + ": урон всем роботам в радиусе " + std::to_string(radius) + " и перегрузка (энергия " + std::to_string(ENERGY_COST) + ")";
}

int AreaStrikeAbility::getEnergyCost() const { return ENERGY_COST; }

bool AreaStrikeAbility::use(Robot& user, Field& field, const Position&) const {
	for (const Position& position : field.getPositionsInRadius(field.getPosition(user), radius)) {
		Robot* victim = field.getCell(position).getOccupant();
		if (victim != nullptr && victim->isAlive()) {
			user.dealDamage(*victim, user.getAttack());
			if (victim->isAlive()) {
				victim->addStatus(statusFactory.create(StatusType::Overload));
			}
		}
	}
	return true;
}

bool AreaStrikeAbility::canUpgrade() const { return radius < MAX_RADIUS; }

std::string AreaStrikeAbility::getUpgradeDescription() const {
	return "радиус " + std::to_string(radius) + " -> " + std::to_string(radius + 1);
}

void AreaStrikeAbility::upgrade() {
	if (!canUpgrade()) {
		throw std::logic_error("Способность уже улучшена до максимума");
	}
	++radius;
}
