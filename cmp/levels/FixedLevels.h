#pragma once

#include <istream>
#include <random>
#include <string>
#include <vector>
#include "Level.h"

class FixedLevels {
public:
	explicit FixedLevels(const std::string& path);
	explicit FixedLevels(std::istream& file);
	bool hasNext(int number) const;
	Level create(int number, std::mt19937&) const;

private:
	void read(std::istream& file);
	std::vector<Level> levels;
};
