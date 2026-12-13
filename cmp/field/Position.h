#pragma once

#include <string>

struct Position {
	int x;
	int y;

	std::string toString() const {
		return "(" + std::to_string(x) + ", " + std::to_string(y) + ")";
	}

	bool operator==(const Position& other) const {
		return x == other.x && y == other.y;
	}
};
