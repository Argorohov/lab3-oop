#include "ItemPickupStatus.h"

#include <stdexcept>

ItemPickupStatus::ItemPickupStatus(std::unique_ptr<Item> item) : item(std::move(item)) {
	if (!this->item) {
		throw std::invalid_argument("Статус получения предмета требует предмет");
	}
}

StatusType ItemPickupStatus::getType() const { return StatusType::ItemPickup; }

std::string ItemPickupStatus::getDescription() const { return "Получение предмета"; }

std::unique_ptr<Item> ItemPickupStatus::takeItem() { return std::move(item); }

bool ItemPickupStatus::isExpired() const { return item == nullptr; }
