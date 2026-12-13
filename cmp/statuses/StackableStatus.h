#pragma once

class StackableStatus {
public:
	virtual ~StackableStatus() = default;
	virtual int getAmount() const = 0;
	virtual void extend(int amount) = 0;
};
