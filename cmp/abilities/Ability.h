#pragma once

#include <string>

#include "AbilityType.h"
#include "Position.h"

class Field;
class Robot;

class Ability {
public:
	virtual ~Ability() = default;

	virtual AbilityType getType() const = 0;
	virtual std::string getName() const = 0;
	virtual std::string getDescription() const = 0;
	virtual int getEnergyCost() const = 0;
	virtual bool use(Robot& user, Field& field, const Position& target) const = 0;
	virtual int getUpgradeCount() const = 0;
	virtual bool canUpgrade() const = 0;
	virtual std::string getUpgradeDescription() const = 0;
	virtual void upgrade() = 0;
};
