#pragma once

class TurnDamageSource {
public:
	virtual ~TurnDamageSource() = default;
	virtual int getTurnDamage() const = 0;
};
