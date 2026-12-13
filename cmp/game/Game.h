#pragma once

#include <utility>
#include "GameSession.h"

template<class LevelSource>
class Game final : public GameSession {
public:
	explicit Game(LevelSource source = {})
		: source(std::move(source)) {
		enterLevel(this->source.create(1, randomEngine));
	}

private:
	bool advanceLevel() override {
		if (!source.hasNext(getLevelNumber())) {
			return false;
		}
		enterLevel(source.create(getLevelNumber() + 1, randomEngine));
		return true;
	}

	LevelSource source;
};
