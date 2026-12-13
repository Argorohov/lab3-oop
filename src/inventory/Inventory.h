#pragma once

#include <memory>
#include <vector>

#include "Item.h"

class Inventory {
public:
	void add(std::unique_ptr<Item> item);
	std::unique_ptr<Item> take(std::size_t index);
	std::size_t count() const;
	const Item& get(std::size_t index) const;

private:
	void checkIndex(std::size_t index) const;

	std::vector<std::unique_ptr<Item>> items;
};
