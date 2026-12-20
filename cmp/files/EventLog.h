#pragma once

#include <fstream>
#include <string>

class EventLog {
public:
	enum class Category : unsigned { Program = 1, Game = 2, ProgramError = 4, GameError = 8 };
	static EventLog& instance();

	static EventLog& initialize(unsigned selected, bool separateErrors);

	void write(Category category, const std::string& message);

private:
	EventLog(unsigned selected, bool separateErrors);
	unsigned mask;
	std::string infoPath, errorPath;
	std::ofstream info, errors;
};
