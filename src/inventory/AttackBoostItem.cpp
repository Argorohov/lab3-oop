#include "AttackBoostItem.h"

#include <memory>

#include "AttackBoostStatus.h"
#include "Robot.h"

ItemType AttackBoostItem::getType() const { return ItemType::AttackBoost; }

std::string AttackBoostItem::getName() const { return "Усилитель атаки"; }

std::string AttackBoostItem::getDescription() const {
	return "атака +" + std::to_string(ATTACK_BONUS) + " на " + std::to_string(DURATION_TURNS) + " хода";
}

void AttackBoostItem::use(Robot& user) const {
	user.addStatus(std::make_unique<AttackBoostStatus>(ATTACK_BONUS, DURATION_TURNS));
}
