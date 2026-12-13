#include "KeyBindings.h"

#include <algorithm>
#include <fstream>
#include <set>
#include <sstream>

namespace {
	struct Binding {
		const char* name;
		Command command;
		char key;
		const char* label;
	};

	constexpr Binding defaults[] = {
		{"Up", Command::Up, 'w', "вверх"},
		{"Down", Command::Down, 's', "вниз"},
		{"Left", Command::Left, 'a', "влево"},
		{"Right", Command::Right, 'd', "вправо"},
		{"Inventory", Command::Inventory, 'i', "предмет"},
		{"Display", Command::Display, 'm', "режим"},
		{"EndTurn", Command::EndTurn, '\n', "конец хода"},
		{"Save", Command::Save, 'k', "сохранить"},
		{"Load", Command::Load, 'l', "загрузить"},
		{"Menu", Command::Menu, 'q', "меню"},
		{"Ability1", Command::Ability1, '1', "способность 1"},
		{"Ability2", Command::Ability2, '2', "способность 2"},
		{"Ability3", Command::Ability3, '3', "способность 3"},
		{"Ability4", Command::Ability4, '4', "способность 4"},
		{"Ability5", Command::Ability5, '5', "способность 5"},
		{"Ability6", Command::Ability6, '6', "способность 6"},
		{"Ability7", Command::Ability7, '7', "способность 7"},
		{"Ability8", Command::Ability8, '8', "способность 8"},
		{"Ability9", Command::Ability9, '9', "способность 9"},
	};
}

KeyBindings::KeyBindings() { reset(); }

void KeyBindings::reset() {
	bindings.clear();
	for (const auto& entry : defaults) {
		bindings.emplace(entry.key, entry.command);
	}
}

std::string KeyBindings::load(const std::string& path) {
	reset();
	std::ifstream file(path);
	if (!file) {
		return "Не удалось открыть " + path;
	}
	std::map<char, Command> candidate;
	std::set<Command> assigned;
	std::string line;
	int lineNumber = 0;
	while (std::getline(file, line)) {
		++lineNumber;
		std::istringstream row(line);
		std::string name, key, extra;
		if (!(row >> name)) {
			continue;
		}
		const auto error = path + ", строка " + std::to_string(lineNumber) + ": ";
		if (!(row >> key) || row >> extra) {
			return error + "ожидаются команда и клавиша";
		}
		auto entry = std::find_if(std::begin(defaults), std::end(defaults),
			[&name](const Binding& binding) { return name == binding.name; });
		if (entry == std::end(defaults)) {
			return error + "неизвестная команда " + name;
		}
		char code;
		if (key == "ENTER") {
			code = '\n';
		} else if (key == "SPACE") {
			code = ' ';
		} else if (key.size() == 1 && key[0] >= '!' && key[0] <= '~') {
			code = key[0];
			if (code >= 'A' && code <= 'Z') code += 'a' - 'A';
		} else {
			return error + "неизвестная клавиша " + key;
		}
		if (!assigned.insert(entry->command).second) {
			return error + "повтор команды " + name;
		}
		if (!candidate.emplace(code, entry->command).second) {
			return error + "повтор клавиши " + key;
		}
	}
	if (file.bad()) return "Ошибка чтения " + path;
	for (const auto& entry : defaults) {
		if (!assigned.count(entry.command)) return "Пропущена команда " + std::string(entry.name);
	}
	bindings.swap(candidate);
	return {};
}

Command KeyBindings::lookup(char key) const {
	if (key >= 'A' && key <= 'Z') key += 'a' - 'A';
	auto found = bindings.find(key);
	return found == bindings.end() ? Command::Unknown : found->second;
}

std::string KeyBindings::describe() const {
	std::string result;
	for (const auto& entry : defaults) {
		auto it = std::find_if(bindings.begin(), bindings.end(),
			[&entry](const auto& pair) { return pair.second == entry.command; });
		char key = it->first;
		std::string label = key == '\n' ? "Enter" : key == ' ' ? "Space" : std::string(1, key);
		if (!result.empty()) result += ", ";
		result += label + " — " + entry.label;
	}
	return result;
}
