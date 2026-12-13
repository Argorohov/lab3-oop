#pragma once

#include "Ability.h"

class TargetedAbility : public Ability {
public:
	virtual int getRange() const = 0;
};
