#pragma once

#include "Status.h"
#include "StackableStatus.h"
#include "DamageAbsorber.h"

class ShieldStatus : public Status, public StackableStatus, public DamageAbsorber {
public:
	explicit ShieldStatus(int strength);

	StatusType getType() const override;
	std::string getDescription() const override;
	int getAmount() const override;
	void extend(int amount) override;
	int absorbDamage(int damage) override;
	bool isExpired() const override;

private:
	int strength;
};
