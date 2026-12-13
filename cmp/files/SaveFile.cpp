#include "SaveFile.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>
#include "AttackBoostStatus.h"
#include "BurnStatus.h"
#include "EndlessLevels.h"
#include "FixedLevels.h"
#include "Game.h"
#include "ItemFactory.h"
#include "OverloadStatus.h"
#include "RandomLevels.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"
#include "TargetedAbility.h"

namespace {
	constexpr char path[] = "robots.sav";
	constexpr int maxInt = std::numeric_limits<int>::max();
}

SavedGame SaveFile::create(SavedGame::Mode mode, std::string maps) const {
	SavedGame game{mode, std::move(maps), nullptr};
	switch (mode) {
		case SavedGame::Mode::Fixed: {
			std::istringstream input(game.fixedMaps);
			game.session = std::make_unique<Game<FixedLevels>>(FixedLevels(input));
			break;
		}
		case SavedGame::Mode::Random: game.session = std::make_unique<Game<RandomLevels<3>>>(); break;
		case SavedGame::Mode::Endless: game.session = std::make_unique<Game<EndlessLevels>>(); break;
	}
	return game;
}

SavedGame SaveFile::newGame(SavedGame::Mode mode) const {
	std::string maps;
	if (mode == SavedGame::Mode::Fixed) {
		std::ifstream file("levels.txt");
		if (!file) throw std::runtime_error("Не удалось открыть levels.txt");
		maps.assign(std::istreambuf_iterator<char>(file), {});
	}
	return create(mode, std::move(maps));
}

int SaveFile::number(std::istream& input, int minimum, int maximum) const {
	int value;
	if (!(input >> value) || value < minimum || value > maximum) {
		throw std::runtime_error("Недопустимое или пропущенное число в сохранении");
	}
	return value;
}

void SaveFile::writeRobot(std::ostream& out, const Robot& robot, Position p) const {
	out << p.x << ' ' << p.y << ' ' << int(robot.belonging) << ' ' << robot.speed << ' '
		<< robot.rank << ' ' << robot.health << ' ' << robot.energy << ' ' << robot.experience << ' '
		<< robot.pendingRankUpChoices << '\n';
	out << robot.getAbilityCount() << '\n';
	for (std::size_t i = 0; i < robot.getAbilityCount(); ++i) {
		const auto& ability = robot.getAbility(i);
		out << int(ability.getType()) << ' ' << ability.getUpgradeCount() << '\n';
	}
	out << robot.statuses.statuses.size() << '\n';
	for (const auto& status : robot.statuses.statuses) {
		out << int(status->getType());
		if (auto* stack = dynamic_cast<const StackableStatus*>(status.get())) out << ' ' << stack->getAmount();
		if (auto* boost = dynamic_cast<const AttackModifier*>(status.get())) out << ' ' << boost->getAttackBonus();
		out << '\n';
	}
}

void SaveFile::write(const SavedGame& game) const {
	const auto& s = *game.session;
	auto temp = std::filesystem::path(path);
	temp += "." + std::to_string(std::random_device{}()) + ".tmp";
	try {
		std::ofstream out(temp, std::ios::binary);
		out.exceptions(std::ios::badbit | std::ios::failbit);
		out << "ROBOTS 1\n" << int(game.mode) << ' ' << std::quoted(game.fixedMaps) << '\n';
		out << s.levelNumber << ' ' << s.movePoints << ' ' << s.enemyRank << ' ' << s.enemySpeed
			<< ' ' << int(s.state) << ' ' << int(game.pending) << '\n';
		out << s.randomEngine << '\n' << s.field.getSize() << '\n';
		for (int y = 0; y < s.field.getSize(); ++y) {
			for (int x = 0; x < s.field.getSize(); ++x) {
				const auto& cell = s.field.getCell({x, y});
				out << int(cell.getTerrain()) << ' ' << cell.getStatusTypes().size();
				for (auto type : cell.getStatusTypes()) out << ' ' << int(type);
				out << '\n';
			}
		}
		out << s.factories.size() << '\n';
		for (const auto& f : s.factories) out << f.topLeft.x << ' ' << f.topLeft.y << ' ' << f.period << ' ' << f.turnsPassed << '\n';
		writeRobot(out, s.player, s.field.getPosition(s.player));
		out << s.player.getItemCount() << '\n';
		for (std::size_t i = 0; i < s.player.getItemCount(); ++i) out << int(s.player.getItem(i).getType()) << '\n';
		out << s.robots.size() << '\n';
		for (const auto& robot : s.robots) writeRobot(out, *robot, s.field.getPosition(*robot));
		out << "END\n";
		out.close();
		std::filesystem::rename(temp, path);
	} catch (...) {
		std::error_code ignored;
		std::filesystem::remove(temp, ignored);
		throw;
	}
}

void SaveFile::readRobot(std::istream& in, GameSession& s, bool isPlayer) const {
	const int last = s.field.getSize() - 1;
	Position p{number(in, 0, last), number(in, 0, last)};
	auto side = static_cast<Belonging>(number(in, isPlayer ? 0 : 1, isPlayer ? 0 : 2));
	int speed = number(in, 0, maxInt);
	int rank = number(in, 1, Robot::MAX_RANK);
	Robot* robot;
	if (isPlayer) {
		if (speed != s.player.getSpeed()) throw std::runtime_error("Неверная скорость игрока");
		robot = &s.player;
		robot->rank = rank;
		robot->applyRankStats();
	} else {
		s.robots.push_back(std::make_unique<Robot>(side, speed, rank));
		robot = s.robots.back().get();
	}
	robot->health = number(in, 1, robot->maxHealth);
	robot->energy = number(in, 0, robot->maxEnergy);
	robot->experience = number(in, 0, rank == Robot::MAX_RANK ? 0 : robot->experienceToNextRank - 1);
	robot->pendingRankUpChoices = number(in, 0, isPlayer ? rank - 1 : 0);
	int abilities = number(in, 0, 4);
	for (int i = 0; i < abilities; ++i) {
		auto ability = AbilityFactory().create(static_cast<AbilityType>(number(in, 0, 3)));
		int upgrades = number(in, 0, 3);
		for (int j = 0; j < upgrades; ++j) ability->upgrade();
		robot->addAbility(std::move(ability));
	}
	int statuses = number(in, 0, 5);
	std::set<StatusType> seen;
	for (int i = 0; i < statuses; ++i) {
		auto type = static_cast<StatusType>(number(in, 0, 4));
		if (!seen.insert(type).second) throw std::runtime_error("Повтор статуса");
		switch (type) {
			case StatusType::Slow: robot->addStatus(std::make_unique<SlowStatus>(number(in, 1, maxInt))); break;
			case StatusType::Burn: robot->addStatus(std::make_unique<BurnStatus>(number(in, 1, maxInt))); break;
			case StatusType::Shield: robot->addStatus(std::make_unique<ShieldStatus>(number(in, 1, maxInt))); break;
			case StatusType::Overload: robot->addStatus(std::make_unique<OverloadStatus>()); break;
			case StatusType::AttackBoost: {
				int turns = number(in, 1, maxInt);
				int bonus = number(in, 1, maxInt - robot->getAttack());
				robot->addStatus(std::make_unique<AttackBoostStatus>(bonus, turns));
				break;
			}
			default: throw std::runtime_error("Недопустимый статус робота");
		}
	}
	s.field.placeRobot(*robot, p);
}

SavedGame SaveFile::load() const {
	std::ifstream in(path, std::ios::binary);
	if (!in) throw std::runtime_error("Не удалось открыть robots.sav");
	std::string tag, maps;
	if (!(in >> tag) || tag != "ROBOTS") throw std::runtime_error("Неизвестный формат сохранения");
	number(in, 1, 1);
	auto mode = static_cast<SavedGame::Mode>(number(in, 1, 3));
	if (!(in >> std::quoted(maps)) || (mode != SavedGame::Mode::Fixed && !maps.empty())) {
		throw std::runtime_error("Неверное описание кампании");
	}
	auto game = create(mode, std::move(maps));
	auto& s = *game.session;
	s.levelNumber = number(in, 1, mode == SavedGame::Mode::Random ? 3 : maxInt - 1);
	if (mode == SavedGame::Mode::Fixed) {
		std::istringstream source(game.fixedMaps);
		if (!FixedLevels(source).hasNext(s.levelNumber - 1)) throw std::runtime_error("Неизвестный уровень");
	}
	s.movePoints = number(in, 0, s.player.getSpeed());
	s.enemyRank = number(in, 1, Robot::MAX_RANK);
	s.enemySpeed = number(in, 0, maxInt);
	s.state = static_cast<GameSession::State>(number(in, 0, 1));
	game.pending = static_cast<Command>(number(in, 0, int(Command::Unknown)));
	// Проверяем все слова генератора и его индекс до передачи стандартному оператору чтения.
	std::ostringstream engineData;
	bool hasState = false;
	for (std::size_t i = 0; i < std::mt19937::state_size; ++i) {
		unsigned long long word;
		if (!(in >> word) || word > std::mt19937::max()) throw std::runtime_error("Неверное состояние генератора");
		hasState |= i == 0 ? (word >> 31) != 0 : word != 0;
		engineData << word << ' ';
	}
	if (!hasState) throw std::runtime_error("Пустое состояние генератора");
	engineData << number(in, 0, std::mt19937::state_size);
	std::istringstream engineInput(engineData.str());
	if (!(engineInput >> s.randomEngine)) throw std::runtime_error("Ошибка чтения генератора");
	int size = number(in, Field::MIN_SIZE, Field::MAX_SIZE);
	s.field = Field(size);
	s.robots.clear();
	s.factories.clear();
	int factoryCells = 0;
	for (int y = 0; y < size; ++y) {
		for (int x = 0; x < size; ++x) {
			Position p{x, y};
			auto terrain = static_cast<Terrain>(number(in, 0, int(Terrain::Factory)));
			s.field.setTerrain(p, terrain);
			factoryCells += terrain == Terrain::Factory;
			int count = number(in, 0, Cell::MAX_STATUSES);
			std::set<StatusType> types;
			for (int i = 0; i < count; ++i) {
				auto type = static_cast<StatusType>(number(in, 0, int(StatusType::ItemPickup)));
				if (type == StatusType::AttackBoost || !types.insert(type).second) throw std::runtime_error("Неверный статус клетки");
				s.field.addCellStatus(p, type);
			}
		}
	}
	int factories = number(in, 0, size * size / 4);
	std::set<std::pair<int, int>> occupied;
	for (int i = 0; i < factories; ++i) {
		Position p{number(in, 0, size - 2), number(in, 0, size - 2)};
		int period = number(in, 1, maxInt);
		auto& f = s.factories.emplace_back(p, period);
		f.turnsPassed = number(in, 0, period - 1);
		for (Position cell : f.getOccupiedPositions()) {
			if (s.field.getCell(cell).getTerrain() != Terrain::Factory || !occupied.emplace(cell.x, cell.y).second) {
				throw std::runtime_error("Неверное размещение завода");
			}
		}
	}
	if (factoryCells != 4 * factories) throw std::runtime_error("Неполное описание заводов");
	readRobot(in, s, true);
	int items = number(in, 0, maxInt);
	for (int i = 0; i < items; ++i) s.player.addItem(ItemFactory().create(static_cast<ItemType>(number(in, 0, 2))));
	int robots = number(in, 0, size * size - 1);
	for (int i = 0; i < robots; ++i) readRobot(in, s, false);
	if (!(in >> tag) || tag != "END" || (in >> std::ws && in.peek() != EOF)) throw std::runtime_error("Неверный конец сохранения");
	bool victory = s.state == GameSession::State::Victory;
	if (victory != (s.field.countAliveRobots(Belonging::Enemy) == 0) || (victory && mode == SavedGame::Mode::Endless)) {
		throw std::runtime_error("Некорректное состояние кампании");
	}
	if (game.pending != Command::Unknown) {
		int slot = int(game.pending) - int(Command::Ability1);
		bool item = game.pending == Command::Inventory && items > 0;
		bool target = slot >= 0 && slot < int(s.player.getAbilityCount()) &&
			dynamic_cast<const TargetedAbility*>(&s.player.getAbility(slot));
		if (!item && !target) throw std::runtime_error("Неверное ожидаемое действие");
	}
	return game;
}
