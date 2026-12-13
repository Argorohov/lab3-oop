#pragma once

class MovementBlocker {
public:
	virtual ~MovementBlocker() = default;
	virtual bool blocksMovement() const = 0;
};
