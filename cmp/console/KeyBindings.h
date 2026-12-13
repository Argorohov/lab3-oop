#pragma once

#include <map>
#include <string>
#include "Command.h"

class KeyBindings {
public:
	KeyBindings();
	std::string load(const std::string& path);
	Command lookup(char key) const;
	std::string describe() const;

private:
	void reset();
	std::map<char, Command> bindings;
};
