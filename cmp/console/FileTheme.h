#pragma once

#include <string>
#include "FieldPalette.h"

class FileTheme {
public:
	explicit FileTheme(std::string path);
	FieldPalette palette() const;

private:
	std::string path;
};
