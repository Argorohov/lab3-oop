#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include "ConsoleRenderer.h"

#include <iostream>

void ConsoleRenderer::initializeConsole() {
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	HANDLE outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD mode = 0;
	if (GetConsoleMode(outputHandle, &mode)) {
		SetConsoleMode(outputHandle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	}
#endif
}

void ConsoleRenderer::render(const Field& field) const {
	for (int y = 0; y < field.getSize(); ++y) {
		for (int x = 0; x < field.getSize(); ++x) {
			const Cell& cell = field.getCell({x, y});
			std::cout << palette.draw(cell, mode);
		}
		std::cout << '\n';
	}
}

void ConsoleRenderer::switchMode() {
	switch (mode) {
		case DisplayMode::Standard: mode = DisplayMode::Enemies; break;
		case DisplayMode::Enemies: mode = DisplayMode::Impassable; break;
		case DisplayMode::Impassable: mode = DisplayMode::Statuses; break;
		case DisplayMode::Statuses: mode = DisplayMode::Standard; break;
	}
}

std::string ConsoleRenderer::getModeName() const {
	switch (mode) {
		case DisplayMode::Enemies: return "подсветка врагов";
		case DisplayMode::Impassable: return "подсветка непроходимых клеток";
		case DisplayMode::Statuses: return "подсветка клеток со статусами";
		default: return "стандартный";
	}
}

void ConsoleRenderer::renderStatus(const Robot& player, int enemiesLeft, int movePoints) const {
	std::cout << "Здоровье: " << player.getHealth() << "/" << player.getMaxHealth()
	          << "  Энергия: " << player.getEnergy() << "/" << player.getMaxEnergy()
	          << "  Ранг: " << player.getRank()
	          << "  Опыт: " << player.getExperience() << "/" << player.getExperienceToNextRank()
	          << "  Ход: " << movePoints << "/" << player.getSpeed()
	          << "  Врагов: " << enemiesLeft << '\n';
}

void ConsoleRenderer::renderAbilities(const Robot& robot) const {
	std::cout << "Способности:";
	for (std::size_t i = 0; i < robot.getAbilityCount(); ++i) {
		const Ability& ability = robot.getAbility(i);
		std::cout << "  " << i + 1 << ") " << ability.getName() << " [" << ability.getEnergyCost() << "]";
	}
	std::cout << '\n';
}

void ConsoleRenderer::renderStatuses(const Robot& robot) const {
	std::vector<std::string> descriptions = robot.getStatusDescriptions();
	if (descriptions.empty()) {
		return;
	}
	std::cout << "Статусы:";
	for (const std::string& description : descriptions) {
		std::cout << "  " << description;
	}
	std::cout << '\n';
}

void ConsoleRenderer::renderInventory(const PlayerRobot& robot) const {
	std::cout << "Инвентарь:";
	if (robot.getItemCount() == 0) {
		std::cout << "  пусто\n";
		return;
	}
	for (std::size_t i = 0; i < robot.getItemCount(); ++i) {
		const Item& item = robot.getItem(i);
		std::cout << "  " << i + 1 << ") " << item.getName() << " (" << item.getDescription() << ")";
	}
	std::cout << '\n';
}

void ConsoleRenderer::renderOptions(const std::string& title, const std::vector<std::string>& options) const {
	std::cout << title << '\n';
	for (std::size_t i = 0; i < options.size(); ++i) {
		std::cout << "  " << i + 1 << ") " << options[i] << '\n';
	}
}

void ConsoleRenderer::renderMessage(const std::string& message) const {
	std::cout << message << '\n';
}
