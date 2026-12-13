#include "FixedLevels.h"

#include <fstream>
#include <stdexcept>
#include "Robot.h"

FixedLevels::FixedLevels(const std::string& path) {
	std::ifstream file(path);
	if (!file) {
		throw std::runtime_error("Не удалось открыть файл уровней: " + path);
	}
	read(file);
}

FixedLevels::FixedLevels(std::istream& file) { read(file); }

void FixedLevels::read(std::istream& file) {
	while (file >> std::ws && file.peek() != std::char_traits<char>::eof()) {
		int size, rank;
		const std::string prefix = "Уровень " + std::to_string(levels.size() + 1) + ": ";
		if (!(file >> size >> rank) || size < Field::MIN_SIZE || size > Field::MAX_SIZE ||
			rank < 1 || rank > Robot::MAX_RANK) {
			throw std::runtime_error(prefix + "неверный размер поля или ранг врагов");
		}
		Level level(size);
		level.enemyRank = rank;
		int starts = 0;
		for (int y = 0; y < size; ++y) {
			std::string row;
			if (!(file >> row) || row.size() != static_cast<std::size_t>(size)) {
				throw std::runtime_error(prefix + "неверная длина строки " + std::to_string(y + 1));
			}
			for (int x = 0; x < size; ++x) {
				const Position p{x, y};
				switch (row[x]) {
					case '.': break;
					case '#': level.field.setTerrain(p, Terrain::Wall); break;
					case '~': level.field.setTerrain(p, Terrain::Ice); break;
					case ':': level.field.setTerrain(p, Terrain::Sand); break;
					case 'P': level.start = p; ++starts; break;
					case 'E': level.enemies.push_back(p); break;
					case 'A': level.allies.push_back(p); break;
					case '*': level.field.addCellStatus(p, StatusType::Burn); break;
					case '+': level.field.addCellStatus(p, StatusType::Shield); break;
					case 'F': level.factories.emplace_back(p, 6); break;
					default: throw std::runtime_error(prefix + "неизвестный символ в строке " + std::to_string(y + 1));
				}
			}
		}
		if (starts != 1 || level.enemies.empty()) {
			throw std::runtime_error(prefix + "нужны одна стартовая клетка и хотя бы один враг");
		}
		for (const auto& factory : level.factories) {
			for (Position p : factory.getOccupiedPositions()) {
				if (!level.field.isInside(p) || level.field.getCell(p).getTerrain() != Terrain::Normal ||
					!level.field.getCell(p).getStatusTypes().empty()) {
					throw std::runtime_error(prefix + "некорректное размещение завода");
				}
				level.field.setTerrain(p, Terrain::Factory);
			}
		}
		if (!level.field.isFree(level.start)) {
			throw std::runtime_error(prefix + "занята стартовая клетка");
		}
		for (const auto& group : {&level.enemies, &level.allies}) {
			for (Position p : *group) {
				if (!level.field.isFree(p)) {
					throw std::runtime_error(prefix + "робот внутри завода");
				}
			}
		}
		levels.push_back(std::move(level));
	}
	if (levels.empty()) {
		throw std::runtime_error("Файл уровней пуст");
	}
}

bool FixedLevels::hasNext(int number) const {
	return static_cast<std::size_t>(number) < levels.size();
}

Level FixedLevels::create(int number, std::mt19937&) const {
	return levels.at(number - 1);
}
