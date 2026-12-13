#include "EnergyCellItem.h"

#include "Robot.h"

ItemType EnergyCellItem::getType() const { return ItemType::EnergyCell; }

std::string EnergyCellItem::getName() const { return "Батарея"; }

std::string EnergyCellItem::getDescription() const {
	return "восстанавливает " + std::to_string(ENERGY_AMOUNT) + " энергии";
}

void EnergyCellItem::use(Robot& user) const { user.restoreEnergy(ENERGY_AMOUNT); }
