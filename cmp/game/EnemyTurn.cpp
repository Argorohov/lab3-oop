#include "EventLog.h"
#include "TargetedAbility.h"
#include "EnemyTurn.h"

EnemyTurn::EnemyTurn(std::mt19937& randomEngine)
	: movement(randomEngine) {
}

void EnemyTurn::execute(Field& field, const std::vector<std::unique_ptr<Robot>>& robots, const Robot& player) const {
	for (const auto& robot : robots) {
		if (robot->getBelonging() != Belonging::Enemy || !robot->isAlive()) {
			continue;
		}
		EventLog::instance().write(EventLog::Category::Game, "Ход врага " + field.getPosition(*robot).toString());
		useAbilities(field, *robot, player);
		moveEnemy(field, *robot, player);
		if (!player.isAlive()) {
			return;
		}
	}
}

void EnemyTurn::useAbilities(Field& field, Robot& enemy, const Robot& player) const {
	for (std::size_t index = 0; index < enemy.getAbilityCount(); ++index) {
		while (tryUseAbility(field, enemy, index, player)) {
		}
	}
}

bool EnemyTurn::tryUseAbility(Field& field, Robot& enemy, std::size_t abilityIndex, const Robot& player) const {
	const Ability& ability = enemy.getAbility(abilityIndex);
	Position target = field.getPosition(enemy);
	switch (ability.getType()) {
		case AbilityType::Heal:
			if (!enemyAI.shouldHeal(enemy)) {
				return false;
			}
			break;
		case AbilityType::Teleport: {
			std::optional<Position> teleportTarget = enemyAI.chooseTeleportTarget(field, target, field.getPosition(player), dynamic_cast<const TargetedAbility&>(ability).getRange());
			if (!teleportTarget) {
				return false;
			}
			target = *teleportTarget;
			break;
		}
		default:
			return false;
	}
	return enemy.useAbility(abilityIndex, field, target) == AbilityUseResult::Used;
}

void EnemyTurn::moveEnemy(Field& field, Robot& enemy, const Robot& player) const {
	int movePoints = enemy.getSpeed();
	bool moved = true;
	while (movePoints > 0 && moved) {
		moved = false;
		for (const Position& direction : enemyAI.getPreferredDirections(field.getPosition(enemy), field.getPosition(player))) {
			if (movement.tryMove(field, enemy, direction, movePoints)) {
				moved = true;
				break;
			}
		}
	}
}
