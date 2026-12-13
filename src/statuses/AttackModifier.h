#pragma once

class AttackModifier {
public:
	virtual ~AttackModifier() = default;
	virtual int getAttackBonus() const = 0;
};
