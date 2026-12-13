#include "Inventory.h"

#include <stdexcept>

void Inventory::add(std::unique_ptr<Item> item) {
	if (!item) {
		throw std::invalid_argument("Предмет не задан");
	}
	items.push_back(std::move(item));
}

std::unique_ptr<Item> Inventory::take(std::size_t index) {
	checkIndex(index);
	std::unique_ptr<Item> item = std::move(items[index]);
	items.erase(items.begin() + index);
	return item;
}

std::size_t Inventory::count() const { return items.size(); }

const Item& Inventory::get(std::size_t index) const {
	checkIndex(index);
	return *items[index];
}

void Inventory::checkIndex(std::size_t index) const {
	if (index >= items.size()) {
		throw std::out_of_range("Нет предмета с таким номером");
	}
}
