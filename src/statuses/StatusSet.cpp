#include "StatusSet.h"
#include "StackableStatus.h"
#include "TimedStatus.h"
#include "MovementBlocker.h"
#include "AbilityBlocker.h"
#include "DamageAbsorber.h"
#include "TurnDamageSource.h"
#include "AttackModifier.h"

#include <algorithm>
#include <stdexcept>

void StatusSet::add(std::unique_ptr<Status> status) {
	if (!status) {
		throw std::invalid_argument("Статус не задан");
	}
	auto existing = std::find_if(statuses.begin(), statuses.end(), [&status](const std::unique_ptr<Status>& current) {
		return current->getType() == status->getType();
	});
	if (existing != statuses.end()) {
		auto* current = dynamic_cast<StackableStatus*>(existing->get());
		const auto* incoming = dynamic_cast<const StackableStatus*>(status.get());
		if (current && incoming) {
			current->extend(incoming->getAmount());
		}
	} else {
		statuses.push_back(std::move(status));
	}
}

bool StatusSet::blocksMovement() const {
	return std::any_of(statuses.begin(), statuses.end(), [](const std::unique_ptr<Status>& status) {
		const auto* blocker = dynamic_cast<const MovementBlocker*>(status.get());
		return blocker && blocker->blocksMovement();
	});
}

bool StatusSet::blocksAbilities() const {
	return std::any_of(statuses.begin(), statuses.end(), [](const std::unique_ptr<Status>& status) {
		const auto* blocker = dynamic_cast<const AbilityBlocker*>(status.get());
		return blocker && blocker->blocksAbilities();
	});
}

void StatusSet::notifyAbilityBlocked() {
	for (const auto& status : statuses) {
		if (auto* blocker = dynamic_cast<AbilityBlocker*>(status.get()); blocker && blocker->blocksAbilities()) {
			blocker->onAbilityBlocked();
		}
	}
	removeExpired();
}

int StatusSet::absorbDamage(int damage) {
	for (const auto& status : statuses) {
		if (auto* effect = dynamic_cast<DamageAbsorber*>(status.get())) {
			damage = effect->absorbDamage(damage);
		}
	}
	removeExpired();
	return damage;
}

int StatusSet::getTurnDamage() const {
	int total = 0;
	for (const auto& status : statuses) {
		if (auto* effect = dynamic_cast<TurnDamageSource*>(status.get())) {
			total += effect->getTurnDamage();
		}
	}
	return total;
}

int StatusSet::getAttackBonus() const {
	int total = 0;
	for (const auto& status : statuses) {
		if (auto* effect = dynamic_cast<AttackModifier*>(status.get())) {
			total += effect->getAttackBonus();
		}
	}
	return total;
}

void StatusSet::advanceTurn() {
	for (const auto& status : statuses) {
		if (auto* effect = dynamic_cast<TimedStatus*>(status.get())) {
			effect->advanceTurn();
		}
	}
	removeExpired();
}

std::vector<std::string> StatusSet::getDescriptions() const {
	std::vector<std::string> descriptions;
	for (const auto& status : statuses) {
		descriptions.push_back(status->getDescription());
	}
	return descriptions;
}

void StatusSet::removeExpired() {
	statuses.erase(std::remove_if(statuses.begin(), statuses.end(), [](const std::unique_ptr<Status>& status) {
		return status->isExpired();
	}), statuses.end());
}
