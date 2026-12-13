#pragma once

#include "Item.h"

class AttackBoostItem : public Item {
public:
	ItemType getType() const override;
	std::string getName() const override;
	std::string getDescription() const override;
	void use(Robot& user) const override;

private:
	static constexpr int ATTACK_BONUS = 15;
	static constexpr int DURATION_TURNS = 3;
};
