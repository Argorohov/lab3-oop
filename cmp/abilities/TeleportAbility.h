#pragma once

#include "TargetedAbility.h"

class TeleportAbility : public TargetedAbility {
public:
	AbilityType getType() const override;
	std::string getName() const override;
	std::string getDescription() const override;
	int getEnergyCost() const override;
	int getRange() const override;
	bool use(Robot& user, Field& field, const Position& target) const override;
	int getUpgradeCount() const override { return upgradeCount; }
	bool canUpgrade() const override;
	std::string getUpgradeDescription() const override;
	void upgrade() override;

private:
	static constexpr int BASE_ENERGY_COST = 4;
	static constexpr int MIN_ENERGY_COST = 1;
	static constexpr int RANGE = 5;
	static constexpr int MAX_UPGRADES = BASE_ENERGY_COST - MIN_ENERGY_COST;

	int upgradeCount = 0;
};
