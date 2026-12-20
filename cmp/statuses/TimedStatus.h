#pragma once

class TimedStatus {
public:
	virtual ~TimedStatus() = default;
	virtual void advanceTurn() = 0;
};
