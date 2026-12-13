#include "HealAbility.h"

#include <memory>
#include <stdexcept>

#include "Robot.h"
#include "ShieldStatus.h"

AbilityType HealAbility::getType() const { return AbilityType::Heal; }

std::string HealAbility::getName() const { return "Лечение"; }

std::string HealAbility::getDescription() const {
	return getName() + ": восстанавливает " + std::to_string(getAmount()) + " здоровья, излишек становится щитом (энергия " + std::to_string(ENERGY_COST) + ")";
}

int HealAbility::getEnergyCost() const { return ENERGY_COST; }

bool HealAbility::use(Robot& user, Field&, const Position&) const {
	int excess = getAmount() - (user.getMaxHealth() - user.getHealth());
	user.heal(getAmount());
	if (excess > 0) {
		user.addStatus(std::make_unique<ShieldStatus>(excess));
	}
	return true;
}

bool HealAbility::canUpgrade() const { return upgradeCount < MAX_UPGRADES; }

std::string HealAbility::getUpgradeDescription() const {
	return "лечение " + std::to_string(getAmount()) + " -> " + std::to_string(getAmount() + AMOUNT_PER_UPGRADE);
}

void HealAbility::upgrade() {
	if (!canUpgrade()) {
		throw std::logic_error("Способность уже улучшена до максимума");
	}
	++upgradeCount;
}

int HealAbility::getAmount() const { return BASE_AMOUNT + upgradeCount * AMOUNT_PER_UPGRADE; }
