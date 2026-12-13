#pragma once

#include <memory>
#include <string>
#include <vector>

#include "AbilitySet.h"
#include "AbilityUseResult.h"
#include "Belonging.h"
#include "Position.h"
#include "Status.h"
#include "StatusSet.h"

class Field;

class Robot {
public:
	static constexpr int MAX_RANK = 7;

	Robot(Belonging belonging, int speed, int startingRank = 1);
	void beginLevel();
	virtual ~Robot() = default;

	int getHealth() const;
	int getMaxHealth() const;
	int getAttack() const;
	int getEnergy() const;
	int getMaxEnergy() const;
	int getExperience() const;
	int getExperienceToNextRank() const;
	int getRank() const;
	int getSpeed() const;
	Belonging getBelonging() const;
	std::string getSideName() const;
	bool isAlive() const;
	int getPendingRankUpChoices() const;

	void takeDamage(int amount);
	void heal(int amount);
	void restoreEnergy(int amount);
	void addExperience(int amount);
	void dealDamage(Robot& target, int amount);
	void completeRankUpChoice();

	bool interactWith(Robot& other);

	void addAbility(std::unique_ptr<Ability> ability);
	bool hasAbility(AbilityType type) const;
	std::size_t getAbilityCount() const;
	const Ability& getAbility(std::size_t index) const;
	void upgradeAbility(AbilityType type);
	AbilityUseResult useAbility(std::size_t index, Field& field, const Position& target);
	bool canAffordAnyAbility() const;

	void addStatus(std::unique_ptr<Status> status);
	bool canMove() const;
	std::vector<std::string> getStatusDescriptions() const;
	void updateStatuses();

private:
	friend class SaveFile;
	static constexpr int HEAL_PERCENT = 40;
	static constexpr int KILL_EXPERIENCE = 20;

	void rankUp();
	void applyRankStats();

	Belonging belonging;
	int rank;
	int health;
	int maxHealth;
	int attack;
	int energy;
	int maxEnergy;
	int experience;
	int experienceToNextRank;
	int speed;
	int pendingRankUpChoices;
	AbilitySet abilities;
	StatusSet statuses;
};
