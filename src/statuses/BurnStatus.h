#pragma once

#include "Status.h"
#include "StackableStatus.h"
#include "TimedStatus.h"
#include "TurnDamageSource.h"

class BurnStatus : public Status, public StackableStatus, public TimedStatus, public TurnDamageSource {
public:
	explicit BurnStatus(int turns);

	StatusType getType() const override;
	std::string getDescription() const override;
	int getAmount() const override;
	void extend(int amount) override;
	int getTurnDamage() const override;
	void advanceTurn() override;
	bool isExpired() const override;

private:
	static constexpr int DAMAGE_PER_TURN = 8;

	int turnsLeft;
};
