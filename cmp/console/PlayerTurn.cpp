#include "EventLog.h"
#include "PlayerTurn.h"
#include <stdexcept>
#include "TargetedAbility.h"

#include "Game.h"
#include "EndlessLevels.h"
#include "FixedLevels.h"
#include "RandomLevels.h"

void PlayerTurn::run() {
	std::string error = bindings.load("controls.cfg");
	if (!error.empty()) {
		EventLog::instance().write(EventLog::Category::ProgramError, error);
		renderer.renderMessage(error + ". Используется стандартное управление.");
	}
	while (true) {
		renderer.renderOptions("Главное меню", {"Фиксированные уровни", "Случайная кампания (3 уровня)", "Бесконечная игра", "Выход", "Загрузить сохранение"});
		auto number = input.readNumber();
		if (input.isInputClosed() || number == 4) {
			return;
		}
		try {
			if (number && *number >= 1 && *number <= 3) {
				EventLog::instance().write(EventLog::Category::Program, "Старт новой игры, режим " + std::to_string(*number));
				play(saves.newGame(static_cast<SavedGame::Mode>(*number)));
			} else if (number == 5) {
				EventLog::instance().write(EventLog::Category::Program, "Попытка загрузки из меню");
				auto game = saves.load();
				EventLog::instance().write(EventLog::Category::Program, "Игра загружена");
				play(std::move(game));
			} else {
				renderer.renderMessage("Введите число от 1 до 5");
			}
		} catch (const std::exception& error) {
			EventLog::instance().write(EventLog::Category::ProgramError, error.what());
			renderer.renderMessage(error.what());
		}
	}
}

void PlayerTurn::play(SavedGame game) {
	renderer.renderMessage(bindings.describe());
	renderer.renderMessage("В запросах номера и цели также доступны :save и :load.");
	while (true) {
		auto& session = *game.session;
		Command fileCommand = Command::Unknown;
		try {
			if (session.getPlayer().getAbilityCount() == 0) {
				session.chooseStartingAbility(abilityMenu.chooseStartingAbility());
				continue;
			}
			if (session.getPlayer().getPendingRankUpChoices() > 0) {
				session.chooseReward(abilityMenu.chooseRankUpReward(session.getPlayer()));
				continue;
			}
			if (session.getState() != GameSession::State::Running) {
				EventLog::instance().write(EventLog::Category::Game, session.getState() == GameSession::State::Victory ? "Победа" : "Поражение");
				renderer.render(session.getField());
				renderer.renderMessage(session.getState() == GameSession::State::Victory ? "Победа!" : "Поражение");
				return;
			}
			showState(session);
			if (session.isTurnExhausted()) {
				session.endTurn();
				continue;
			}
			Command command = game.pending == Command::Unknown ? input.readCommand(bindings) : game.pending;
			if (command == Command::Menu) {
				EventLog::instance().write(EventLog::Category::Program, "Возврат в меню");
				renderer.renderMessage("Возврат в меню");
				return;
			}
			if (command == Command::Save || command == Command::Load) {
				fileCommand = command;
			} else {
				game.pending = command;
				handleCommand(command, session);
				game.pending = Command::Unknown;
				continue;
			}
		} catch (Command request) {
			fileCommand = request;
		}
		try {
			if (fileCommand == Command::Save) {
				EventLog::instance().write(EventLog::Category::Program, "Попытка сохранения");
				saves.write(game);
				EventLog::instance().write(EventLog::Category::Program, "Игра сохранена");
				renderer.renderMessage("Игра сохранена");
			} else {
				EventLog::instance().write(EventLog::Category::Program, "Попытка загрузки во время игры");
				game = saves.load();
				EventLog::instance().write(EventLog::Category::Program, "Игра загружена");
				renderer.renderMessage("Игра загружена");
			}
		} catch (const std::exception& error) {
			EventLog::instance().write(EventLog::Category::ProgramError, error.what());
			renderer.renderMessage(std::string("Ошибка файла: ") + error.what());
		}
	}
}

void PlayerTurn::handleCommand(Command command, GameSession& game) {
	if (command == Command::EndTurn) {
		game.endTurn();
	} else if (command == Command::Display) {
		renderer.switchMode();
		renderer.renderMessage("Режим отображения: " + renderer.getModeName());
	} else if (command == Command::Inventory) {
		itemCommand(game);
	} else if (command >= Command::Ability1 && command <= Command::Ability9) {
		abilityCommand(static_cast<int>(command) - static_cast<int>(Command::Ability1), game);
	} else {
		Position direction{};
		if (!toDirection(command, direction)) {
			EventLog::instance().write(EventLog::Category::GameError, "Неизвестная команда");
			renderer.renderMessage("Неизвестная команда");
		} else if (!game.move(direction)) {
			renderer.renderMessage("Туда нельзя");
		}
	}
}

void PlayerTurn::itemCommand(GameSession& game) {
	const auto& player = game.getPlayer();
	if (player.getItemCount() == 0) {
		EventLog::instance().write(EventLog::Category::GameError, "Инвентарь пуст");
		renderer.renderMessage("Инвентарь пуст");
		return;
	}
	renderer.renderMessage("Номер предмета:");
	std::optional<std::size_t> number = input.readNumber(&bindings);
	if (!number || *number < 1 || *number > player.getItemCount()) {
		EventLog::instance().write(EventLog::Category::GameError, "Нет предмета с таким номером");
		renderer.renderMessage("Нет предмета с таким номером");
		return;
	}
	std::size_t index = *number - 1;
	std::string name = player.getItem(index).getName();
	game.useItem(index);
	renderer.renderMessage("Использован предмет: " + name);
}

void PlayerTurn::abilityCommand(std::size_t index, GameSession& game) {
	const auto& player = game.getPlayer();
	const auto& field = game.getField();
	if (index >= player.getAbilityCount()) {
		EventLog::instance().write(EventLog::Category::GameError, "Нет способности с таким номером");
		renderer.renderMessage("Нет способности с таким номером");
		return;
	}
	Position target = field.getPosition(player);
	if (dynamic_cast<const TargetedAbility*>(&player.getAbility(index))) {
		renderer.renderMessage("Цель: смещение dx dy относительно вас (например: 2 -1; x вправо, y вниз)");
		Position offset = {0, 0};
		if (!input.readOffset(offset, bindings)) {
			EventLog::instance().write(EventLog::Category::GameError, "Нужно ввести два целых числа через пробел");
			renderer.renderMessage("Нужно ввести два целых числа через пробел");
			return;
		}
		if (offset.x < -target.x || offset.y < -target.y ||
			offset.x >= field.getSize() - target.x || offset.y >= field.getSize() - target.y) {
			EventLog::instance().write(EventLog::Category::GameError, "Неверная цель");
			renderer.renderMessage("Неверная цель");
			return;
		}
		target = {target.x + offset.x, target.y + offset.y};
	}
	switch (game.useAbility(index, target)) {
		case AbilityUseResult::Used:
			renderer.renderMessage("Способность применена");
			break;
		case AbilityUseResult::NotEnoughEnergy:
			renderer.renderMessage("Не хватает энергии");
			break;
		case AbilityUseResult::Overloaded:
			renderer.renderMessage("Перегрузка: способность не сработала");
			break;
		case AbilityUseResult::InvalidTarget:
			renderer.renderMessage("Неверная цель");
			break;
	}
}

void PlayerTurn::showState(const GameSession& game) const {
	const auto& field = game.getField();
	const auto& player = game.getPlayer();
	renderer.renderMessage("Уровень " + std::to_string(game.getLevelNumber()));
	renderer.render(field);
	renderer.renderStatus(player, field.countAliveRobots(Belonging::Enemy), game.getMovePoints());
	renderer.renderStatuses(player);
	renderer.renderAbilities(player);
	renderer.renderInventory(player);
}

bool PlayerTurn::toDirection(Command command, Position& direction) const {
	switch (command) {
		case Command::Up: direction = {0, -1}; return true;
		case Command::Down: direction = {0, 1}; return true;
		case Command::Left: direction = {-1, 0}; return true;
		case Command::Right: direction = {1, 0}; return true;
		default: return false;
	}
}
