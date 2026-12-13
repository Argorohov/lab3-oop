#include "RangedStrikeAbility.h"

#include <stdexcept>

#include "Field.h"
#include "Robot.h"

AbilityType RangedStrikeAbility::getType() const { return AbilityType::RangedStrike; }

std::string RangedStrikeAbility::getName() const { return "Дальний удар"; }

std::string RangedStrikeAbility::getDescription() const {
	return getName() + ": урон одному роботу в радиусе " + std::to_string(RANGE) + ", атака + " + std::to_string(getDamageBonus()) + " и горение (энергия " + std::to_string(ENERGY_COST) + ")";
}

int RangedStrikeAbility::getEnergyCost() const { return ENERGY_COST; }

int RangedStrikeAbility::getRange() const { return RANGE; }

bool RangedStrikeAbility::use(Robot& user, Field& field, const Position& target) const {
	if (!field.isInside(target) || field.getDistance(field.getPosition(user), target) > RANGE) {
		return false;
	}
	Robot* victim = field.getCell(target).getOccupant();
	if (victim == nullptr || victim == &user || !victim->isAlive()) {
		return false;
	}
	user.dealDamage(*victim, user.getAttack() + getDamageBonus());
	if (victim->isAlive()) {
		victim->addStatus(statusFactory.create(StatusType::Burn));
	}
	return true;
}

bool RangedStrikeAbility::canUpgrade() const { return upgradeCount < MAX_UPGRADES; }

std::string RangedStrikeAbility::getUpgradeDescription() const {
	return "бонус к урону " + std::to_string(getDamageBonus()) + " -> " + std::to_string(getDamageBonus() + DAMAGE_PER_UPGRADE);
}

void RangedStrikeAbility::upgrade() {
	if (!canUpgrade()) {
		throw std::logic_error("Способность уже улучшена до максимума");
	}
	++upgradeCount;
}

int RangedStrikeAbility::getDamageBonus() const { return upgradeCount * DAMAGE_PER_UPGRADE; }
