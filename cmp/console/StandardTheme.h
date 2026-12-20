#pragma once

#include "FieldPalette.h"

class StandardTheme {
public:
	FieldPalette palette() const {
		constexpr std::array<FieldPalette::EntityStyle, 8> styles{{
			{u8"🤖", 36, '@'}, {u8"🟢", 32, 'a'}, {u8"🔴", 31, 'e'}, {u8"🧱", 37, '#'},
			{u8"🏭", 35, 'F'}, {u8"🏜️", 33, ':'}, {u8"🧊", 94, '~'}, {".", 90, '.'}
		}};
		FieldPalette result(styles, 90);
		result.setSymbol(DisplayMode::Statuses, FieldPalette::Entity::Floor, ".", 95);
		return result;
	}
};
