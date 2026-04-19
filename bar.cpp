#include "bar.hpp"
#include "menu.hpp"
#include "theme/theme.hpp"
#include "imgui.h"
#include "imgui_internal.h"
#include <cmath>

namespace ui::bar {

void set_game_alpha(float a) { g_game_alpha = a; }
float game_alpha() { return g_game_alpha; }

void render() {
    if (g_game_alpha < 0.001f) return;

    g_open = ui::menu::g_showMenu;

    float sc = g_sw / 1920.f;
    float bw = 350.f * sc;
    float bh = 10.f;

    ImVec2 bar_min((g_sw * 0.5f) - (bw * 0.5f), g_sh - bh - 10.f);
    ImVec2 bar_max((g_sw * 0.5f) + (bw * 0.5f), g_sh - 10.f);

    ImDrawList* dl = ImGui::GetForegroundDrawList();
    dl->AddRectFilled(bar_min, bar_max, IM_COL32(255, 255, 255, 150), 20.f);

    float padding = 50.f * sc;
    ImVec2 click_min(bar_min.x - padding, bar_min.y - padding);
    ImVec2 click_max(bar_max.x + padding, bar_max.y + padding);

    ImGui::SetNextWindowPos(click_min);
    ImGui::SetNextWindowSize(ImVec2(click_max.x - click_min.x, click_max.y - click_min.y));
    ImGui::Begin("##bar_click", nullptr,
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize);

    if (ImGui::InvisibleButton("##bar_btn", ImVec2(click_max.x - click_min.x, click_max.y - click_min.y))) {
        ui::menu::g_showMenu = !ui::menu::g_showMenu;
        g_open = ui::menu::g_showMenu;
    }

    ImGui::End();
}

} // namespace ui::bar
