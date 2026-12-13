#pragma once

#include <memory>
#include <random>
#include <vector>

#include "Item.h"
#include "ItemType.h"

class ItemFactory {
public:
	std::unique_ptr<Item> create(ItemType type) const;
	std::unique_ptr<Item> createRandom(std::mt19937& randomEngine) const;
	std::vector<ItemType> getAllTypes() const;
};
