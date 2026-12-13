#pragma once

#include <fstream>
#include <string>

class EventLog {
public:
	enum class Category : unsigned { Program = 1, Game = 2, ProgramError = 4, GameError = 8 };
	static EventLog& instance();

	template<bool SeparateErrors>
	void configure(unsigned selected) {
		mask = selected;
		errorPath = SeparateErrors ? "errors.log" : "game.log";
		infoPath = SeparateErrors ? "info.log" : "game.log";
	}

	void write(Category category, const std::string& message);

private:
	EventLog() = default;
	unsigned mask = 0;
	std::string infoPath, errorPath;
	std::ofstream info, errors;
};
