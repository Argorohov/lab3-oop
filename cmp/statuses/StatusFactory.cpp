#include "StatusFactory.h"

#include <stdexcept>

#include "BurnStatus.h"
#include "ItemPickupStatus.h"
#include "OverloadStatus.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"

std::unique_ptr<Status> StatusFactory::create(StatusType type) const {
	switch (type) {
		case StatusType::Slow: return std::make_unique<SlowStatus>(SLOW_TURNS);
		case StatusType::Overload: return std::make_unique<OverloadStatus>();
		case StatusType::Burn: return std::make_unique<BurnStatus>(BURN_TURNS);
		case StatusType::Shield: return std::make_unique<ShieldStatus>(SHIELD_STRENGTH);
		case StatusType::AttackBoost: break;
		case StatusType::ItemPickup: break;
	}
	throw std::invalid_argument("Статус этого типа нельзя создать без параметров");
}

std::unique_ptr<Status> StatusFactory::createForCell(StatusType type, std::mt19937& randomEngine) const {
	if (type == StatusType::ItemPickup) {
		return std::make_unique<ItemPickupStatus>(itemFactory.createRandom(randomEngine));
	}
	return create(type);
}

std::vector<StatusType> StatusFactory::getCellTypes() const {
	return {StatusType::Slow, StatusType::Overload, StatusType::Burn, StatusType::Shield, StatusType::ItemPickup};
}
