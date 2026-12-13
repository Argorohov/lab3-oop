#include "ItemFactory.h"

#include <stdexcept>

#include "AttackBoostItem.h"
#include "EnergyCellItem.h"
#include "HealthPotionItem.h"

std::unique_ptr<Item> ItemFactory::create(ItemType type) const {
	switch (type) {
		case ItemType::HealthPotion: return std::make_unique<HealthPotionItem>();
		case ItemType::EnergyCell: return std::make_unique<EnergyCellItem>();
		case ItemType::AttackBoost: return std::make_unique<AttackBoostItem>();
	}
	throw std::invalid_argument("Неизвестный тип предмета");
}

std::unique_ptr<Item> ItemFactory::createRandom(std::mt19937& randomEngine) const {
	std::vector<ItemType> types = getAllTypes();
	std::uniform_int_distribution<std::size_t> distribution(0, types.size() - 1);
	return create(types[distribution(randomEngine)]);
}

std::vector<ItemType> ItemFactory::getAllTypes() const {
	return {ItemType::HealthPotion, ItemType::EnergyCell, ItemType::AttackBoost};
}
