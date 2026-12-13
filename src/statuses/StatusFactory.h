#pragma once

#include <memory>
#include <random>
#include <vector>

#include "ItemFactory.h"
#include "Status.h"
#include "StatusType.h"

class StatusFactory {
public:
	// Создаёт статус, которому не нужна случайность (способности, щит от лечения и т. д.)
	std::unique_ptr<Status> create(StatusType type) const;
	// Создаёт любой статус клетки; случайность нужна статусу получения предмета
	std::unique_ptr<Status> createForCell(StatusType type, std::mt19937& randomEngine) const;
	std::vector<StatusType> getCellTypes() const;

private:
	static constexpr int SLOW_TURNS = 1;
	static constexpr int BURN_TURNS = 3;
	static constexpr int SHIELD_STRENGTH = 20;

	ItemFactory itemFactory;
};
