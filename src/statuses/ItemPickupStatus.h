#pragma once

#include <memory>

#include "Item.h"
#include "Status.h"

class ItemPickupStatus : public Status {
public:
	explicit ItemPickupStatus(std::unique_ptr<Item> item);

	StatusType getType() const override;
	std::string getDescription() const override;
	std::unique_ptr<Item> takeItem();
	bool isExpired() const override;

private:
	std::unique_ptr<Item> item;
};
