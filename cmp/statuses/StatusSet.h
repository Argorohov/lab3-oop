#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Status.h"

class StatusSet {
public:
	void add(std::unique_ptr<Status> status);
	bool blocksMovement() const;
	bool blocksAbilities() const;
	void notifyAbilityBlocked();
	int absorbDamage(int damage);
	int getTurnDamage() const;
	int getAttackBonus() const;
	void advanceTurn();
	std::vector<std::string> getDescriptions() const;

private:
	friend class SaveFile;
	void removeExpired();

	std::vector<std::unique_ptr<Status>> statuses;
};
