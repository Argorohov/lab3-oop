#pragma once

#include "Ability.h"
#include "StatusFactory.h"

class AreaStrikeAbility : public Ability {
public:
	AbilityType getType() const override;
	std::string getName() const override;
	std::string getDescription() const override;
	int getEnergyCost() const override;
	bool use(Robot& user, Field& field, const Position& target) const override;
	int getUpgradeCount() const override { return radius - START_RADIUS; }
	bool canUpgrade() const override;
	std::string getUpgradeDescription() const override;
	void upgrade() override;

private:
	static constexpr int ENERGY_COST = 5;
	static constexpr int START_RADIUS = 1;
	static constexpr int MAX_RADIUS = 3;

	int radius = START_RADIUS;
	StatusFactory statusFactory;
};
