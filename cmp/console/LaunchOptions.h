#pragma once

#include <string>

class LaunchOptions {
public:
	LaunchOptions(int argc, char* argv[]);
	void run() const;

private:
	void selectCategories(const std::string& list);
	std::string theme;
	unsigned categories = 0;
	bool separateErrors = false;
};
