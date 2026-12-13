#pragma once

#include <iosfwd>
#include "SavedGame.h"

class SaveFile {
public:
	SavedGame newGame(SavedGame::Mode mode) const;
	void write(const SavedGame& game) const;
	SavedGame load() const;

private:
	SavedGame create(SavedGame::Mode mode, std::string maps) const;
	void writeRobot(std::ostream& out, const Robot& robot, Position position) const;
	void readRobot(std::istream& in, GameSession& session, bool player) const;
	int number(std::istream& in, int minimum, int maximum) const;
};
