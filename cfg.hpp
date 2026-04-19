#pragma once

#include "imgui.h"
#include <cstdint>

namespace cfg {
    namespace rage {
        inline bool enabled = true;
        inline bool visible_check = true;
        inline bool fov_check = true;
        inline float fov_radius = 45.0f;
        inline float max_distance = 300.0f;
        inline float smooth = 5.0f;
        inline int hitbox = 0; // 0: Глаза/Голова, 1: Шея, 2: Тело, 3: Бедро
        inline bool draw_fov = true;
        inline ImVec4 fov_color = ImVec4(1.0f, 1.0f, 1.0f, 0.5f);
    }

    // ==================== ESP НАСТРОЙКИ ====================
    namespace esp {
        // Основные переключатели
        inline bool box = false;
        // Настройки для бокса
        inline bool box_shadow = true;  // тень для бокса
        inline bool name = false;
        inline bool health = false;
        inline bool distance = false;
        inline bool snaplines = false;
        inline bool weapon_icon = false;
        inline bool filled_box = false;
        inline bool team_check = false;
        
        // Типы
        inline int box_type = 0;        // 0 - Full, 1 - Corner
        inline int snaplines_type = 0;   // 0 - Bottom, 1 - Top, 2 - Crosshair
        inline int fill_type = 0;        // 0 - Default, 1 - Plut
        
        // Параметры
        inline float box_rounding = 0.f;
        inline float fill_opacity = 0.4f;
        
        // RGB настройки
        inline bool box_rgb = false;
        inline float box_rgb_speed = 1.0f;
        inline bool fill_rgb = false;
        inline float fill_rgb_speed = 1.0f;
        inline bool snaplines_rgb = false;
        inline float snaplines_rgb_speed = 1.0f;
        inline bool name_rgb = false;
        inline float name_rgb_speed = 1.0f;
        inline bool health_rgb = false;
        inline float health_rgb_speed = 1.0f;
        inline bool distance_rgb = false;
        inline float distance_rgb_speed = 1.0f;
        inline bool weapon_rgb = false;
        inline float weapon_rgb_speed = 1.0f;
        
        // Цвета
        inline ImVec4 box_col = ImVec4(162/255.f, 144/255.f, 225/255.f, 1.f);
        inline ImVec4 name_col = ImVec4(1.f, 1.f, 1.f, 1.f);
        inline ImVec4 health_col = ImVec4(162/255.f, 144/255.f, 225/255.f, 1.f);
        inline ImVec4 distance_col = ImVec4(162/255.f, 144/255.f, 225/255.f, 1.f);
        inline ImVec4 snaplines_col = ImVec4(1.f, 1.f, 1.f, 1.f);
        inline ImVec4 fill_col = ImVec4(1.f, 1.f, 1.f, 1.f);
        inline ImVec4 weapon_col = ImVec4(1.f, 1.f, 1.f, 1.f);
        
// ===== НАСТРОЙКИ ДЛЯ КРУГА НА ГОЛОВЕ =====
inline bool head_circle = false;
inline bool head_circle_rgb = false;
inline float head_circle_rgb_speed = 1.0f;
inline ImVec4 head_circle_col = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
inline float head_circle_thickness = 2.0f;  // ← ДОБАВЬ

        // ===== НАСТРОЙКИ ДЛЯ СКЕЛЕТА =====
        inline bool skeleton = false;
        inline bool skeleton_rgb = false;
        inline float skeleton_rgb_speed = 1.0f;
        inline ImVec4 skeleton_col = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
        inline float skeleton_thickness = 1.5f;
    }
    
    // В namespace cfg, после namespace esp добавьте:

namespace crosshair {
    inline bool enable = false;
    inline int type = 0;           // 0 - Dot, 1 - Cross, 2 - Circle, 3 - Crosshair, 4 - TShape
    inline bool rgb = false;
    inline float rgb_speed = 1.0f;
    inline ImVec4 color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    inline float size = 20.0f;     // размер прицела
    inline float thickness = 2.0f; // толщина линий
    inline float gap = 4.0f;       // зазор между линиями (для cross)
}
    
    // В cfg.hpp, после namespace esp, добавьте:

namespace visuals {
    inline int esp_font = 0;           // 0 - Standart (esp.h), 1 - Comfortaa, 2 - Comicsans, 3 - Minecraft, 4 - Pixeloperator, 5 - Verdana
    inline float esp_font_size = 18.0f; // размер шрифта
    inline bool esp_font_outline = true; // обводка текста
    inline float esp_font_outline_thickness = 1.0f; // толщина обводки
}
    
    // ==================== НАСТРОЙКИ ИНТЕРФЕЙСА ====================
namespace settings {
    inline bool background = false;
    inline float background_opacity = 0.27f;
    inline ImVec4 background_color = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
    inline bool background_rgb = false;
    inline float rgb_speed = 1.0f;
    inline bool menu_effect = false;           // ← переименовал
    inline int effect_type = 0;                // 0 - snow, 1 - rain, 2 - heart, 3 - star
    inline float effect_size = 2.0f;           // размер частиц
    inline bool effect_rgb = false;            // RGB для эффекта
    inline float effect_rgb_speed = 1.0f;      // скорость RGB
    inline ImVec4 effect_color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);  // цвет эффекта
    inline ImVec4 accent_color = ImVec4(1.0f, 1.0f, 1.0f, 1.f);
    inline bool accent_rgb = false;
    inline float accent_rgb_speed = 1.0f;
}
    
    // ==================== НАСТРОЙКИ ВАТЕРМАРКА ====================
namespace watermark {
    inline bool enable = true;
    inline bool show_fps = false;
    inline bool show_telegram = false;  // добавил
    inline bool show_time = false;       // добавил
    inline bool show_color_picker = false;
    inline bool text_rgb = false;
    inline float text_rgb_speed = 1.0f;
    inline bool stripe_rgb = false;
    inline float stripe_rgb_speed = 1.0f;
    inline ImVec4 text_color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    inline ImVec4 bg_color = ImVec4(10/255.f, 10/255.f, 15/255.f, 200/255.f);
    inline ImVec4 stripe_color = ImVec4(255/255.f, 255/255.f, 255/255.f, 1.0f);
    }

    // ==================== MISC НАСТРОЙКИ ====================
    namespace misc {
        inline float fov = 90.0f;
        inline float zoom_fov = 100.0f;
        inline bool no_recoil = false;
        inline bool hand_remover = false;
        inline bool add_score = false;
        inline bool strafe = false;
        inline float strafe_speed = 5.0f;
        inline bool air_jump = false;
    }

    // ==================== EXPLOITS НАСТРОЙКИ ====================
    namespace exploits {
        inline bool move_before_timer = false;
        inline bool wallshot = false;
        inline bool fake_lag = false;
        inline bool crouch_speed = false;
        inline bool invisible = false;
        inline bool fast_knife = false;
        inline bool head_scale = false;
        inline float head_scale_value = 1.0f;
        inline bool infinity_ammo = false;
        inline bool godmode = false;
    }
}