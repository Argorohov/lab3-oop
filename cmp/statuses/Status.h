#pragma once

#include <string>

#include "StatusType.h"

class Status {
public:
	virtual ~Status() = default;

	virtual StatusType getType() const = 0;
	virtual std::string getDescription() const = 0;
	virtual bool isExpired() const = 0;
};
