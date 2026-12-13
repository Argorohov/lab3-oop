#include "HealthPotionItem.h"

#include "Robot.h"

ItemType HealthPotionItem::getType() const { return ItemType::HealthPotion; }

std::string HealthPotionItem::getName() const { return "Лечебное зелье"; }

std::string HealthPotionItem::getDescription() const {
	return "восстанавливает " + std::to_string(HEAL_AMOUNT) + " здоровья";
}

void HealthPotionItem::use(Robot& user) const { user.heal(HEAL_AMOUNT); }
