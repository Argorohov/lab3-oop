#include "OverloadStatus.h"

StatusType OverloadStatus::getType() const { return StatusType::Overload; }

std::string OverloadStatus::getDescription() const { return "Перегрузка"; }

bool OverloadStatus::blocksAbilities() const { return true; }

void OverloadStatus::onAbilityBlocked() { abilityAttempted = true; }

bool OverloadStatus::isExpired() const { return abilityAttempted; }
