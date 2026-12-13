#pragma once

class AbilityBlocker {
public:
	virtual ~AbilityBlocker() = default;
	virtual bool blocksAbilities() const = 0;
	virtual void onAbilityBlocked() = 0;
};
