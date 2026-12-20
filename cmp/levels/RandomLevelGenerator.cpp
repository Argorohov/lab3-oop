#include "RandomLevelGenerator.h"

#include <algorithm>
#include "FieldGenerator.h"
#include "LevelGenerationException.h"
#include "Robot.h"

Level RandomLevelGenerator::create(int number, std::mt19937& engine) const {
	FieldGenerator generator;
	for (int attempt = 0; attempt < 10; ++attempt) {
		Level level(12);
		generator.generateTerrain(level.field, engine);
		try {
			level.factories.push_back(generator.placeFactory(level.field, 6, engine));
		} catch (const LevelGenerationException&) {
			continue;
		}
		generator.generateCellStatuses(level.field, engine, number);
		auto positions = level.field.getFreePositions();
		std::shuffle(positions.begin(), positions.end(), engine);
		const int enemyCount = 3 + std::min(number - 1, 7);
		level.start = positions.at(0);
		level.enemies.assign(positions.begin() + 1, positions.begin() + 1 + enemyCount);
		level.allies.assign(positions.begin() + 1 + enemyCount, positions.begin() + 3 + enemyCount);
		level.enemyRank = std::min(number, Robot::MAX_RANK);
		level.enemySpeed += std::max(0, number - Robot::MAX_RANK);
		return level;
	}
	throw LevelGenerationException("Не удалось разместить завод на случайной карте");
}
