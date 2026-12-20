#pragma once

#include "TargetedAbility.h"
#include "StatusFactory.h"

class RangedStrikeAbility : public TargetedAbility {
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
	static constexpr int ENERGY_COST = 3;
	static constexpr int RANGE = 3;
	static constexpr int DAMAGE_PER_UPGRADE = 10;
	static constexpr int MAX_UPGRADES = 3;

	int getDamageBonus() const;

	int upgradeCount = 0;
	StatusFactory statusFactory;
};
