#pragma once

#include <string>

#include "ItemType.h"

class Robot;

class Item {
public:
	virtual ~Item() = default;

	virtual ItemType getType() const = 0;
	virtual std::string getName() const = 0;
	virtual std::string getDescription() const = 0;
	virtual void use(Robot& user) const = 0;
};
