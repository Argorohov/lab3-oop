#pragma once

#include "Status.h"
#include "AbilityBlocker.h"

class OverloadStatus : public Status, public AbilityBlocker {
public:
	StatusType getType() const override;
	std::string getDescription() const override;
	bool blocksAbilities() const override;
	void onAbilityBlocked() override;
	bool isExpired() const override;

private:
	bool abilityAttempted = false;
};
