#include "EventLog.h"
#include "ItemPickupStatus.h"
#include "PlayerRobot.h"
#include "Robot.h"

#include <algorithm>
#include <stdexcept>

Robot::Robot(Belonging belonging, int speed, int startingRank)
	: belonging(belonging),
	  rank(startingRank),
	  health(0),
	  maxHealth(0),
	  attack(0),
	  energy(0),
	  maxEnergy(0),
	  experience(0),
	  experienceToNextRank(0),
	  speed(speed),
	  pendingRankUpChoices(0) {
	if (rank < 1 || rank > MAX_RANK) {
		throw std::invalid_argument("Недопустимый начальный ранг");
	}
	if (speed < 0) {
		throw std::invalid_argument("Скорость не может быть отрицательной");
	}
	applyRankStats();
	health = maxHealth;
	energy = maxEnergy;
}

void Robot::beginLevel() {
	energy = maxEnergy;
	statuses = StatusSet{};
}

void Robot::applyRankStats() {
	maxHealth = 70 + 30 * rank;
	maxEnergy = 8 + 2 * rank;
	attack = 35 + 5 * rank;
	experienceToNextRank = 20 * rank;
}

int Robot::getHealth() const { return health; }
int Robot::getMaxHealth() const { return maxHealth; }
int Robot::getAttack() const { return attack + statuses.getAttackBonus(); }
int Robot::getEnergy() const { return energy; }
int Robot::getMaxEnergy() const { return maxEnergy; }
int Robot::getExperience() const { return experience; }
int Robot::getExperienceToNextRank() const { return experienceToNextRank; }
int Robot::getRank() const { return rank; }
int Robot::getSpeed() const { return speed; }
Belonging Robot::getBelonging() const { return belonging; }
bool Robot::isAlive() const { return health > 0; }
int Robot::getPendingRankUpChoices() const { return pendingRankUpChoices; }

void Robot::takeDamage(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Урон не может быть отрицательным");
	}
	health = std::max(0, health - statuses.absorbDamage(amount));
}

void Robot::heal(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Лечение не может быть отрицательным");
	}
	if (isAlive()) {
		health = std::min(maxHealth, health + amount);
	}
}

void Robot::restoreEnergy(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Энергия не может быть отрицательной");
	}
	energy = std::min(maxEnergy, energy + amount);
}

void Robot::addExperience(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Опыт не может быть отрицательным");
	}
	if (rank == MAX_RANK) {
		return;
	}
	experience += amount;
	while (rank < MAX_RANK && experience >= experienceToNextRank) {
		experience -= experienceToNextRank;
		rankUp();
	}
	if (rank == MAX_RANK) {
		experience = 0;
	}
}

std::string Robot::getSideName() const {
	switch (belonging) {
		case Belonging::Player: return "Игрок";
		case Belonging::Enemy: return "Враг";
		default: return "Союзник";
	}
}

void Robot::rankUp() {
	++rank;
	EventLog::instance().write(EventLog::Category::Game, getSideName() + ": повышение ранга до " + std::to_string(rank));
	applyRankStats();
	health = maxHealth;
	energy = maxEnergy;
	if (belonging == Belonging::Player) {
		++pendingRankUpChoices;
	}
}

void Robot::dealDamage(Robot& target, int amount) {
	bool wasAlive = target.isAlive();
	target.takeDamage(amount);
	if (wasAlive && !target.isAlive()) {
		addExperience(KILL_EXPERIENCE);
	}
}

void Robot::completeRankUpChoice() {
	if (pendingRankUpChoices == 0) {
		throw std::logic_error("Нет ожидающих выборов при повышении ранга");
	}
	--pendingRankUpChoices;
}

bool Robot::interactWith(Robot& other) {
	if (&other == this || !isAlive() || !other.isAlive()) {
		return false;
	}
	bool isHostile = (belonging == Belonging::Enemy) != (other.belonging == Belonging::Enemy);
	if (isHostile) {
		dealDamage(other, getAttack());
		return true;
	}
	if (belonging == Belonging::Enemy) {
		return false;
	}
	heal(std::max(1, maxHealth * HEAL_PERCENT / 100));
	return true;
}

void Robot::addAbility(std::unique_ptr<Ability> ability) { abilities.add(std::move(ability)); }

bool Robot::hasAbility(AbilityType type) const { return abilities.has(type); }

std::size_t Robot::getAbilityCount() const { return abilities.count(); }

const Ability& Robot::getAbility(std::size_t index) const { return abilities.get(index); }

void Robot::upgradeAbility(AbilityType type) { abilities.upgrade(type); }

AbilityUseResult Robot::useAbility(std::size_t index, Field& field, const Position& target) {
	const Ability& ability = abilities.get(index);
	const auto action = getSideName() + ": " + ability.getName() + ", цель " + target.toString();
	int cost = ability.getEnergyCost();
	if (energy < cost) {
		EventLog::instance().write(EventLog::Category::GameError, action + ": не хватает энергии");
		return AbilityUseResult::NotEnoughEnergy;
	}
	if (statuses.blocksAbilities()) {
		statuses.notifyAbilityBlocked();
		EventLog::instance().write(EventLog::Category::Game, action + ": перегрузка");
		return AbilityUseResult::Overloaded;
	}
	if (!ability.use(*this, field, target)) {
		EventLog::instance().write(EventLog::Category::GameError, action + ": неверная цель");
		return AbilityUseResult::InvalidTarget;
	}
	energy -= cost;
	EventLog::instance().write(EventLog::Category::Game, action + ": применена");
	return AbilityUseResult::Used;
}

bool Robot::canAffordAnyAbility() const { return abilities.canAfford(energy); }

void Robot::addStatus(std::unique_ptr<Status> status) {
	if (!status) {
		throw std::invalid_argument("Статус не задан");
	}
	if (auto* pickup = dynamic_cast<ItemPickupStatus*>(status.get())) {
		if (auto* player = dynamic_cast<PlayerRobot*>(this)) {
			player->addItem(pickup->takeItem());
		}
		return;
	}
	if (!status->isExpired()) {
		statuses.add(std::move(status));
	}
}

bool Robot::canMove() const { return !statuses.blocksMovement(); }

std::vector<std::string> Robot::getStatusDescriptions() const { return statuses.getDescriptions(); }

void Robot::updateStatuses() {
	if (!isAlive()) {
		return;
	}
	int turnDamage = statuses.getTurnDamage();
	if (turnDamage > 0) {
		takeDamage(turnDamage);
	}
	statuses.advanceTurn();
}
