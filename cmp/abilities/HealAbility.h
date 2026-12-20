#pragma once

#include "Ability.h"

class HealAbility : public Ability {
public:
	AbilityType getType() const override;
	std::string getName() const override;
	std::string getDescription() const override;
	int getEnergyCost() const override;
	bool use(Robot& user, Field& field, const Position& target) const override;
	int getUpgradeCount() const override { return upgradeCount; }
	bool canUpgrade() const override;
	std::string getUpgradeDescription() const override;
	void upgrade() override;

private:
	static constexpr int ENERGY_COST = 4;
	static constexpr int BASE_AMOUNT = 30;
	static constexpr int AMOUNT_PER_UPGRADE = 15;
	static constexpr int MAX_UPGRADES = 3;

	int getAmount() const;

	int upgradeCount = 0;
};
