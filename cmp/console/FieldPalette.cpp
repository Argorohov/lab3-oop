#include "FieldPalette.h"
#include "Robot.h"

namespace {
	constexpr const char* smallSquare = u8"■";
	constexpr const char* wideSymbols[] = {u8"⬛", u8"🤖", u8"🟢", u8"🔴", u8"🧱", u8"🏭", u8"🏜️", u8"🧊"};
}

int FieldPalette::symbolWidth(const std::string& symbol) {
	if (symbol == smallSquare) return 1;
	if (symbol.size() == 1 && symbol[0] >= '!' && symbol[0] <= '~') return 1;
	for (const char* glyph : wideSymbols) {
		if (symbol == glyph) return 2;
	}
	return 0;
}

FieldPalette::FieldPalette(const std::array<EntityStyle, 8>& styles, int dimmedColor)
	: dimmedColor(dimmedColor) {
	for (std::size_t entity = 0; entity < styles.size(); ++entity) {
		const auto& style = styles[entity];
		dimmedSymbols[entity] = style.dimmedSymbol;
		for (std::size_t mode = 0; mode < symbols.size(); ++mode) {
			setSymbol(static_cast<DisplayMode>(mode), static_cast<Entity>(entity), style.symbol, style.color);
		}
	}
}

void FieldPalette::setSymbol(DisplayMode mode, Entity entity, const std::string& symbol, int color) {
	auto& style = symbols.at(static_cast<std::size_t>(mode)).at(static_cast<std::size_t>(entity));
	const bool narrow = symbolWidth(symbol) == 1;
	style.normal = "\033[" + std::to_string(color) + "m" + symbol + "\033[0m" + (narrow ? " " : "");
	// Color emoji have their own palette, so use monochrome glyphs for dimmed cells.
	const auto dimmed = narrow && symbol != smallSquare ? symbol : std::string(1, dimmedSymbols.at(static_cast<std::size_t>(entity)));
	style.dimmed = "\033[" + std::to_string(dimmedColor) + "m" + dimmed + "\033[0m ";
}

void FieldPalette::setHighlight(DisplayMode mode, int background) {
	highlights.at(static_cast<std::size_t>(mode)) = "\033[" + std::to_string(background) + "m";
}

FieldPalette::Entity FieldPalette::entityOf(const Cell& cell) const {
	if (cell.isOccupied()) {
		switch (cell.getOccupant()->getBelonging()) {
			case Belonging::Player: return Entity::Player;
			case Belonging::Ally: return Entity::Ally;
			case Belonging::Enemy: return Entity::Enemy;
		}
	}
	switch (cell.getTerrain()) {
		case Terrain::Wall: return Entity::Wall;
		case Terrain::Factory: return Entity::Factory;
		case Terrain::Sand: return Entity::Sand;
		case Terrain::Ice: return Entity::Ice;
		default: return Entity::Floor;
	}
}

std::string FieldPalette::draw(const Cell& cell, DisplayMode mode) const {
	Entity entity = entityOf(cell);
	const auto index = static_cast<std::size_t>(mode);
	bool highlight = (mode == DisplayMode::Enemies && entity == Entity::Enemy)
		|| (mode == DisplayMode::Impassable && !cell.isPassable())
		|| (mode == DisplayMode::Statuses && !cell.getStatusTypes().empty());
	const auto& symbol = symbols.at(index).at(static_cast<std::size_t>(entity));
	if (mode == DisplayMode::Standard) return symbol.normal;
	return highlight ? highlights.at(index) + symbol.normal : symbol.dimmed;
}
