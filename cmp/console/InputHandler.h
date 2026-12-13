#pragma once

#include <optional>

#include "Position.h"
#include "KeyBindings.h"

class InputHandler {
public:
	Command readCommand(const KeyBindings& bindings) const;
	bool readOffset(Position& offset, const KeyBindings& bindings) const;
	std::optional<std::size_t> readNumber(const KeyBindings* bindings = nullptr) const;
	bool isInputClosed() const;

private:
	void checkFileCommand(const std::string& line, const KeyBindings& bindings) const;
};
