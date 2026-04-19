#pragma once

#include <cstdint>
#include "../other/vector3.h"
#include "../game/math.hpp"

namespace aimbot {
    void tick(uint64_t player_manager);
    void draw_fov();
    
    // Вспомогательные математические функции для наводки
    Vector3 get_player_location(uint64_t player);
    Vector3 get_bone_position(uint64_t player, int bone_offset);
    float get_distance_2d(Vector3 from, Vector3 to);
    bool is_in_fov(Vector3 local_pos, Vector3 enemy_pos, Vector3 current_angles, float fov_radius);
    bool is_visible(uint64_t player);
    Vector3 to_euler_rad(Quaternion q1);
    Vector3 normalize_angles(Vector3 angles);
    float normalize_angle(float angle);
    Vector3 smooth_aim(Vector3 current_angles, Vector3 target_angles, float smoothness);
}
