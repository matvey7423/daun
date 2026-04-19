#pragma once

#include "imgui.h"
#include <cstdint>
#include <map>
#include "../other/vector3.h"
#include "../game/math.hpp"

// Структура для TMatrix
struct TMatrix {
    float position[4];
    float rotation[4];
    float scale[4];
};

// Структура для анимации ESP (можно удалить если не используется)
struct PlayerAnimState {
    bool was_alive = true;
    float death_time = 0.0f;
    float alpha = 1.0f;
};

namespace visuals {
    // Хранилище состояний анимации (можно удалить если не используется)
    inline std::map<uint64_t, PlayerAnimState> g_player_anim_states;
    
    void draw();
    void dbox(const ImVec2& t, const ImVec2& b, float a);
    void dhp(int hp, const ImVec2& t, const ImVec2& b, float box_h, float a);
    void dnick(const char* name, const ImVec2& box_min, float cx, float sz, float a);
    void ddist(float dist, float x, float y, float sz, float a);
    void dsnaplines(const ImVec2& box_min, const ImVec2& box_max, float a);
    void dfill(const ImVec2& box_min, const ImVec2& box_max, float a);
    void draw_text_outlined(ImDrawList* dl, ImFont* font, float size, const ImVec2& pos, ImU32 color, const char* text);
    void dweapon(uint64_t player, const ImVec2& box_min, const ImVec2& box_max, float a);
    void dskeleton(uint64_t player, const matrix& viewMatrix, float a);
    void draw_crosshair();  // ← ДОБАВИТЬ ЭТУ СТРОКУ
    
    // ===== ДОБАВЛЯЕМ ОБЪЯВЛЕНИЯ =====
    Vector3 get_bone_position(uint64_t player, int bone_offset);
    void dheadcircle(uint64_t player, float a);
}