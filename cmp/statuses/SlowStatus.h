#pragma once

#include "Status.h"
#include "StackableStatus.h"
#include "TimedStatus.h"
#include "MovementBlocker.h"

class SlowStatus : public Status, public StackableStatus, public TimedStatus, public MovementBlocker {
public:
	explicit SlowStatus(int turns);

	StatusType getType() const override;
	std::string getDescription() const override;
	int getAmount() const override;
	void extend(int amount) override;
	bool blocksMovement() const override;
	void advanceTurn() override;
	bool isExpired() const override;

private:
	int turnsLeft;
};
