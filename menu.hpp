#pragma once
#include "imgui.h"

namespace ui::menu {

extern bool g_showMenu;

void render();
void updateESPFont();
ImFont* getCurrentESPFont();

} // namespace ui::menu
