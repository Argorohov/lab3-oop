#include "LaunchOptions.h"

#include <map>
#include <sstream>
#include <stdexcept>
#include "EventLog.h"
#include "FileTheme.h"
#include "PlayerTurn.h"

LaunchOptions::LaunchOptions(int argc, char* argv[]) {
	for (int i = 1; i < argc; ++i) {
		std::string arg = argv[i];
		if (arg == "--theme" && i + 1 < argc) theme = argv[++i];
		else if (arg == "--log" && i + 1 < argc) selectCategories(argv[++i]);
		else if (arg == "--split-logs") separateErrors = true;
		else throw std::invalid_argument("Запуск: game [--theme theme.cfg] [--log none|all|program,game,program-error,game-error] [--split-logs]");
	}
}

void LaunchOptions::selectCategories(const std::string& list) {
	using Category = EventLog::Category;
	const std::map<std::string, Category> names{
		{"program", Category::Program}, {"game", Category::Game},
		{"program-error", Category::ProgramError}, {"game-error", Category::GameError}
	};
	categories = 0;
	if (list == "none") return;
	if (list == "all") {
		for (const auto& entry : names) categories |= static_cast<unsigned>(entry.second);
		return;
	}
	if (list.empty() || list.back() == ',') throw std::invalid_argument("Пустая категория журнала");
	std::istringstream input(list);
	std::string name;
	while (std::getline(input, name, ',')) {
		auto it = names.find(name);
		if (it == names.end()) throw std::invalid_argument("Неизвестная категория журнала: " + name);
		categories |= static_cast<unsigned>(it->second);
	}
}

void LaunchOptions::run() const {
	auto& log = EventLog::instance();
	if (separateErrors) log.configure<true>(categories);
	else log.configure<false>(categories);
	log.write(EventLog::Category::Program, "Запуск программы");
	if (theme.empty()) {
		PlayerTurn console(StandardTheme{});
		console.run();
	} else {
		PlayerTurn console(FileTheme{theme});
		console.run();
	}
	log.write(EventLog::Category::Program, "Завершение программы");
}
