#include "EventLog.h"

#include <iostream>

EventLog::EventLog(unsigned selected, bool separateErrors)
	: mask(selected), infoPath(separateErrors ? "info.log" : "game.log"),
	  errorPath(separateErrors ? "errors.log" : "game.log") {}

EventLog& EventLog::instance() {
	static EventLog log(0, false);
	return log;
}

EventLog& EventLog::initialize(unsigned selected, bool separateErrors) {
	auto& log = instance();
	log = EventLog(selected, separateErrors);
	return log;
}

void EventLog::write(Category category, const std::string& message) {
	if (!(mask & static_cast<unsigned>(category))) return;
	const char* name = "";
	switch (category) {
		case Category::Program: name = "program"; break;
		case Category::Game: name = "game"; break;
		case Category::ProgramError: name = "program-error"; break;
		case Category::GameError: name = "game-error"; break;
	}
	bool separate = infoPath != errorPath &&
		(category == Category::ProgramError || category == Category::GameError);
	auto& file = separate ? errors : info;
	const auto& path = separate ? errorPath : infoPath;
	if (!file.is_open()) file.open(path, std::ios::app);
	file << '[' << name << "] " << message << std::endl;
	if (!file) {
		std::cerr << "Не удалось записать " << path << ". Журнал отключён.\n";
		mask = 0;
	}
}
