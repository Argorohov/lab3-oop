#pragma once

#include <array>
#include <string>
#include "Cell.h"
#include "DisplayMode.h"

class FieldPalette {
public:
	static int symbolWidth(const std::string& symbol);
	enum class Entity { Player, Ally, Enemy, Wall, Factory, Sand, Ice, Floor };
	struct EntityStyle {
		const char* symbol;
		int color;
		char dimmedSymbol;
	};
	FieldPalette(const std::array<EntityStyle, 8>& styles, int dimmedColor);
	void setSymbol(DisplayMode mode, Entity entity, const std::string& symbol, int color);
	void setHighlight(DisplayMode mode, int background);
	std::string draw(const Cell& cell, DisplayMode mode) const;

private:
	Entity entityOf(const Cell& cell) const;
	struct CellStyle {
		std::string normal;
		std::string dimmed;
	};
	std::array<std::array<CellStyle, 8>, 4> symbols;
	std::array<std::string, 4> highlights;
	std::array<char, 8> dimmedSymbols;
	int dimmedColor;
};
