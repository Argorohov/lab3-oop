#pragma once

#include "AbilityType.h"

struct AbilityChoice {
	enum class Kind {
		Learn,
		Upgrade
	};

	Kind kind;
	AbilityType type;
};
