#pragma once

#include "Robot.h"
#include "Inventory.h"

class PlayerRobot final : public Robot {
public:
	explicit PlayerRobot(int speed);
	void addItem(std::unique_ptr<Item> item);
	std::size_t getItemCount() const;
	const Item& getItem(std::size_t index) const;
	void useItem(std::size_t index);

private:
	Inventory inventory;
};
