#include "FieldGenerator.h"

#include <algorithm>
#include <utility>

#include "LevelGenerationException.h"
#include "StatusFactory.h"

void FieldGenerator::generateTerrain(Field& field, std::mt19937& randomEngine) const {
	int size = field.getSize();
	std::vector<Position> positions;
	for (int y = 0; y < size; ++y) {
		for (int x = 0; x < size; ++x) {
			positions.push_back({x, y});
		}
	}
	std::shuffle(positions.begin(), positions.end(), randomEngine);

	int total = size * size;
	int index = 0;
	const std::pair<Terrain, int> layers[] = {
		{Terrain::Wall, total * WALL_PERCENT / 100},
		{Terrain::Sand, total * SAND_PERCENT / 100},
		{Terrain::Ice, total * ICE_PERCENT / 100},
	};
	for (const auto& [terrain, count] : layers) {
		for (int i = 0; i < count; ++i, ++index) {
			field.setTerrain(positions[index], terrain);
		}
	}
}

RobotFactory FieldGenerator::placeFactory(Field& field, int period, std::mt19937& randomEngine) const {
	std::vector<Position> candidates = field.getFreePositions();
	std::shuffle(candidates.begin(), candidates.end(), randomEngine);
	for (const Position& topLeft : candidates) {
		RobotFactory factory(topLeft, period);
		std::vector<Position> occupied = factory.getOccupiedPositions();
		bool canPlace = std::all_of(occupied.begin(), occupied.end(), [&field](const Position& position) {
			return field.isFree(position) && field.getCell(position).getTerrain() == Terrain::Normal;
		});
		if (canPlace) {
			for (const Position& position : occupied) {
				field.setTerrain(position, Terrain::Factory);
			}
			return factory;
		}
	}
	throw LevelGenerationException("Не удалось разместить завод");
}

void FieldGenerator::generateCellStatuses(Field& field, std::mt19937& engine, int levelNumber) const {
	auto positions = field.getFreePositions();
	std::shuffle(positions.begin(), positions.end(), engine);
	const int percent = 20 + 5 * std::min(levelNumber - 1, 8);
	const std::size_t count = positions.size() * percent / 100;
	auto types = StatusFactory().getCellTypes();
	std::bernoulli_distribution hasSecondStatus(0.25);
	for (std::size_t i = 0; i < count; ++i) {
		std::shuffle(types.begin(), types.end(), engine);
		field.addCellStatus(positions[i], types[0]);
		if (hasSecondStatus(engine)) {
			field.addCellStatus(positions[i], types[1]);
		}
	}
}
