#pragma once

#include "Item.h"

class HealthPotionItem : public Item {
public:
	ItemType getType() const override;
	std::string getName() const override;
	std::string getDescription() const override;
	void use(Robot& user) const override;

private:
	static constexpr int HEAL_AMOUNT = 40;
};
