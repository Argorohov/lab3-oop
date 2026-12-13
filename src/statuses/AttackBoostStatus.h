#pragma once

#include "Status.h"
#include "StackableStatus.h"
#include "TimedStatus.h"
#include "AttackModifier.h"

class AttackBoostStatus : public Status, public StackableStatus, public TimedStatus, public AttackModifier {
public:
	AttackBoostStatus(int bonus, int turns);

	StatusType getType() const override;
	std::string getDescription() const override;
	int getAmount() const override;
	void extend(int amount) override;
	int getAttackBonus() const override;
	void advanceTurn() override;
	bool isExpired() const override;

private:
	int bonus;
	int turnsLeft;
};
