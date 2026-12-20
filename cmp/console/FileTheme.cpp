#include "FileTheme.h"
#include "StandardTheme.h"

#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <utility>

FileTheme::FileTheme(std::string path) : path(std::move(path)) {}

FieldPalette FileTheme::palette() const {
	std::ifstream file(path);
	if (!file) throw std::runtime_error("Не удалось открыть оформление: " + path);
	using Entity = FieldPalette::Entity;
	const std::map<std::string, DisplayMode> modes{
		{"standard", DisplayMode::Standard}, {"enemies", DisplayMode::Enemies},
		{"impassable", DisplayMode::Impassable}, {"statuses", DisplayMode::Statuses}
	};
	const std::map<std::string, Entity> entities{
		{"player", Entity::Player}, {"ally", Entity::Ally}, {"enemy", Entity::Enemy}, {"wall", Entity::Wall},
		{"factory", Entity::Factory}, {"sand", Entity::Sand}, {"ice", Entity::Ice}, {"floor", Entity::Floor}
	};
	FieldPalette result = StandardTheme{}.palette();
	std::set<std::pair<std::string, std::string>> assigned;
	std::string line;
	int lineNumber = 0;
	while (std::getline(file, line)) {
		++lineNumber;
		std::istringstream row(line);
		std::string mode, entity, symbol, extra;
		if (!(row >> mode) || mode.front() == '#') continue;
		auto problem = [&](const std::string& reason) {
			return std::runtime_error(path + ", строка " + std::to_string(lineNumber) + ": " + reason);
		};
		if (!modes.count(mode) || !(row >> entity)) throw problem("ожидаются режим и сущность");
		if (!assigned.emplace(mode, entity).second) throw problem("повтор настройки");
		int color;
		if (entity == "highlight") {
			if (mode == "standard" || !(row >> color) || row >> extra ||
				!((color >= 40 && color <= 47) || (color >= 100 && color <= 107))) {
				throw problem("неверный фон подсветки");
			}
			result.setHighlight(modes.at(mode), color);
		} else {
			if (!entities.count(entity) || !(row >> symbol >> color) || row >> extra ||
				FieldPalette::symbolWidth(symbol) == 0 ||
				!((color >= 30 && color <= 37) || (color >= 90 && color <= 97))) {
				throw problem("ожидаются сущность, поддерживаемый символ клетки и цвет текста");
			}
			result.setSymbol(modes.at(mode), entities.at(entity), symbol, color);
		}
	}
	if (file.bad()) throw std::runtime_error("Ошибка чтения оформления: " + path);
	return result;
}
