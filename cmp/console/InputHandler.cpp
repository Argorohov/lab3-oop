#include "InputHandler.h"

#include <cctype>
#include <iostream>
#include <locale>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

Command InputHandler::readCommand(const KeyBindings& bindings) const {
#ifdef _WIN32
	if (_isatty(_fileno(stdin))) {
		int key = _getch();
		if (key == 0 || key == 224) {
			_getch();
			return Command::Unknown;
		}
		return bindings.lookup(key == '\r' ? '\n' : static_cast<char>(key));
	}
#else
	termios previous{};
	if (isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &previous) == 0) {
		auto raw = previous;
		raw.c_lflag &= ~(ICANON | ECHO);
		raw.c_cc[VMIN] = 1;
		raw.c_cc[VTIME] = 0;
		if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == 0) {
			int key = std::cin.get();
			tcsetattr(STDIN_FILENO, TCSANOW, &previous);
			return key == EOF ? Command::Menu : bindings.lookup(static_cast<char>(key));
		}
	}
#endif
	std::string line;
	if (!std::getline(std::cin, line)) return Command::Menu;
	if (line.empty()) return bindings.lookup('\n');
	return line.size() == 1 ? bindings.lookup(line[0]) : Command::Unknown;
}

void InputHandler::checkFileCommand(const std::string& line, const KeyBindings& bindings) const {
	if (line == ":save") throw Command::Save;
	if (line == ":load") throw Command::Load;
	if (line.size() == 1 && (line[0] < '0' || line[0] > '9')) {
		Command action = bindings.lookup(line[0]);
		if (action == Command::Save || action == Command::Load) throw action;
	}
}

bool InputHandler::readOffset(Position& offset, const KeyBindings& bindings) const {
	std::string line;
	if (!std::getline(std::cin, line)) {
		return false;
	}
	checkFileCommand(line, bindings);
	std::istringstream stream(line);
	Position parsed = {0, 0};
	std::string extra;
	if (!(stream >> parsed.x >> parsed.y) || (stream >> extra)) {
		return false;
	}
	offset = parsed;
	return true;
}

std::optional<std::size_t> InputHandler::readNumber(const KeyBindings* bindings) const {
	std::string line;
	if (!std::getline(std::cin, line)) {
		return std::nullopt;
	}
	if (bindings) checkFileCommand(line, *bindings);
	std::istringstream stream(line);
	std::size_t number = 0;
	std::string extra;
	if (!(stream >> number) || (stream >> extra)) {
		return std::nullopt;
	}
	return number;
}

bool InputHandler::isInputClosed() const {
	return std::cin.eof();
}
