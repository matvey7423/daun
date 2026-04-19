#include "aimbot.hpp"
#include "visuals.hpp"
#include "../ui/cfg.hpp"
#include "../game/game.hpp"
#include "../game/offsets.hpp"
#include "../game/player.hpp"
#include "../other/debug_log.hpp"
#include "../ui/theme/theme.hpp"
#include "imgui.h"
#include <cmath>
#include <algorithm>
#include <chrono>

#define Rad2Deg1 (180.0f / M_PI)
#define Deg2Rad1 (M_PI / 180.0f)

namespace aimbot {
    namespace {
        bool allow_log(std::chrono::steady_clock::time_point& last, int ms) noexcept {
            const auto now = std::chrono::steady_clock::now();
            if (std::chrono::duration_cast<std::chrono::milliseconds>(now - last).count() >= ms) {
                last = now;
                return true;
            }
            return false;
        }
    }

    // Иерархический расчет позиции кости (Единственный верный способ для Unity)
    Vector3 get_world_position(uint64_t transform_obj) {
        if (!addr_valid(transform_obj)) return Vector3(0, 0, 0);

        uint64_t matrix_ptr = rpm<uint64_t>(transform_obj + offsets::skeleton::matrix_ptr());
        if (!addr_valid(matrix_ptr)) return Vector3(0, 0, 0);

        int index = rpm<int>(transform_obj + offsets::skeleton::index());
        if (index < 0 || index > 1000) return Vector3(0, 0, 0); // Sanity check

        uint64_t matrix_list = rpm<uint64_t>(matrix_ptr + offsets::skeleton::matrix_list());
        uint64_t matrix_indices = rpm<uint64_t>(matrix_ptr + 0x20);

        if (!addr_valid(matrix_list) || !addr_valid(matrix_indices)) return Vector3(0, 0, 0);

        TMatrix t_matrix = rpm<TMatrix>(matrix_list + (sizeof(TMatrix) * index));
        Vector3 result(t_matrix.position[0], t_matrix.position[1], t_matrix.position[2]);

        int transform_index = rpm<int>(matrix_indices + (sizeof(int) * index));
        int count = 0;

        while (transform_index >= 0 && count < 120) {
            if (transform_index > 1000) break; // Sanity check

            TMatrix parent_matrix = rpm<TMatrix>(matrix_list + (sizeof(TMatrix) * transform_index));

            float qx = parent_matrix.rotation[0], qy = parent_matrix.rotation[1], qz = parent_matrix.rotation[2], qw = parent_matrix.rotation[3];
            float sx = parent_matrix.scale[0], sy = parent_matrix.scale[1], sz = parent_matrix.scale[2];
            float px = parent_matrix.position[0], py = parent_matrix.position[1], pz = parent_matrix.position[2];

            result.x *= sx; result.y *= sy; result.z *= sz;

            float tx = 2.0f * (qy * result.z - qz * result.y);
            float ty = 2.0f * (qz * result.x - qx * result.z);
            float tz = 2.0f * (qx * result.y - qy * result.x);

            result.x += qw * tx + (qy * tz - qz * ty);
            result.y += qw * ty + (qz * tx - qx * tz);
            result.z += qw * tz + (qx * ty - qy * tx);

            result.x += px; result.y += py; result.z += pz;

            transform_index = rpm<int>(matrix_indices + (sizeof(int) * transform_index));
            count++;
        }

        return result;
    }

    Vector3 get_bone_position(uint64_t player, int bone_offset) {
        if (!addr_valid(player)) return Vector3(0, 0, 0);

        uint64_t character_view = rpm<uint64_t>(player + offsets::player::character_view());
        if (!addr_valid(character_view)) return Vector3(0, 0, 0);

        // Force visibility update (Trick from Functions.h)
        wpm<bool>(character_view + 0x30, true);

        uint64_t biped_map = rpm<uint64_t>(character_view + offsets::skeleton::biped_map());
        if (!addr_valid(biped_map)) return Vector3(0, 0, 0);

        uint64_t bone_transform = rpm<uint64_t>(biped_map + bone_offset);
        if (!addr_valid(bone_transform)) return Vector3(0, 0, 0);

        uint64_t transform_obj = rpm<uint64_t>(bone_transform + offsets::skeleton::transform_object());
        return get_world_position(transform_obj);
    }

    bool is_visible(uint64_t player) {
        uint64_t occlusion_controller = rpm<uint64_t>(player + offsets::player::occlusion_controller());
        if (addr_valid(occlusion_controller)) {
            int visibility_state = rpm<int>(occlusion_controller + offsets::occlusion::visibility_state());
            int occlusion_state = rpm<int>(occlusion_controller + offsets::occlusion::occlusion_state());
            return (visibility_state == 2 && occlusion_state != 1);
        }
        return false;
    }

    void draw_fov() {
        if (!cfg::rage::enabled || !cfg::rage::draw_fov) return;
        ImVec2 screen_center(g_sw / 2.0f, g_sh / 2.0f);
        ImU32 color = ImGui::ColorConvertFloat4ToU32(cfg::rage::fov_color);
        ImGui::GetForegroundDrawList()->AddCircle(screen_center, cfg::rage::fov_radius * 1.5f, color, 100, 1.5f);
    }

    void tick(uint64_t player_manager) {
        static auto last_fail_log = std::chrono::steady_clock::now();
        static auto last_target_log = std::chrono::steady_clock::now();
        static auto last_no_target_log = std::chrono::steady_clock::now();

        if (!cfg::rage::enabled || !player_manager) return;

        uint64_t local_player = rpm<uint64_t>(player_manager + offsets::manager::local());
        if (!addr_valid(local_player)) {
            if (allow_log(last_fail_log, 1500)) debuglog::log("[AIMBOT] fail: local invalid");
            return;
        }

        uint64_t aim_controller = rpm<uint64_t>(local_player + offsets::player::aim_controller());
        if (!addr_valid(aim_controller)) {
            if (allow_log(last_fail_log, 1500)) debuglog::log("[AIMBOT] fail: aim_controller invalid");
            return;
        }

        uint64_t aiming_data_ptr = offsets::aim::aiming_data();
        uint64_t aiming_data = (aiming_data_ptr == 0) ? aim_controller : rpm<uint64_t>(aim_controller + aiming_data_ptr);

        if (!addr_valid(aiming_data)) {
            if (allow_log(last_fail_log, 1500)) debuglog::log("[AIMBOT] fail: aiming_data invalid");
            return;
        }

        // Angle Jump Protection
        float current_pitch = rpm<float>(aiming_data + offsets::aim::pitch());
        float current_yaw = rpm<float>(aiming_data + offsets::aim::yaw());

        static float last_pitch = 0.0f;
        static float last_yaw = 0.0f;
        
        float pitch_delta_chk = std::abs(current_pitch - last_pitch);
        float yaw_delta_chk = std::abs(current_yaw - last_yaw);
        if (yaw_delta_chk > 180.0f) yaw_delta_chk = 360.0f - yaw_delta_chk;

        if (pitch_delta_chk > 45.0f || yaw_delta_chk > 45.0f) {
            last_pitch = current_pitch;
            last_yaw = current_yaw;
            if (allow_log(last_fail_log, 2000)) {
                debuglog::log("[AIMBOT] guard: angle jump pitch_delta=%.2f yaw_delta=%.2f",
                              pitch_delta_chk, yaw_delta_chk);
            }
            return;
        }

        int local_team = get_prop<int>(local_player, "team");
        if (local_team == 0) local_team = rpm<int>(local_player + offsets::player::team());

        // Получаем позицию камеры
        uint64_t main_camera = rpm<uint64_t>(local_player + offsets::player::main_camera());
        matrix view_matrix = player::view_matrix(local_player);
        if (view_matrix.m11 == 0.0f && view_matrix.m22 == 0.0f && view_matrix.m33 == 0.0f) {
            if (allow_log(last_fail_log, 1500)) debuglog::log("[AIMBOT] fail: view_matrix invalid");
            return;
        }

        // Берем позицию камеры из той же цепочки, что и у рабочих ESP-расчетов.
        // Если камера не читается, используем позицию локального игрока как fallback.
        Vector3 local_origin = player::position(local_player);
        Vector3 cam_pos = local_origin;
        cam_pos.y += 1.55f;
        if (addr_valid(main_camera)) {
            uint64_t cam_transform = rpm<uint64_t>(main_camera + offsets::camera::transform());
            if (addr_valid(cam_transform)) {
                uint64_t cam_transform_obj = rpm<uint64_t>(cam_transform + offsets::skeleton::transform_object());
                if (addr_valid(cam_transform_obj)) {
                    Vector3 maybe_cam_pos = get_world_position(cam_transform_obj);
                    if ((maybe_cam_pos.x != 0.0f || maybe_cam_pos.y != 0.0f || maybe_cam_pos.z != 0.0f) &&
                        (maybe_cam_pos - local_origin).magnitude() < 3.5f) {
                        cam_pos = maybe_cam_pos;
                    }
                }
            }
        }

        uint64_t best_target = 0;
        float best_screen_dist = 999999.0f;
        Vector3 best_target_pos;

        uint64_t list_ptr = rpm<uint64_t>(player_manager + offsets::manager::list());
        if (!addr_valid(list_ptr)) {
            if (allow_log(last_fail_log, 1500)) debuglog::log("[AIMBOT] fail: list_ptr invalid");
            return;
        }

        int list_size = rpm<int>(list_ptr + offsets::manager::list_size());
        if (list_size <= 0 || list_size > 64) {
            if (allow_log(last_fail_log, 1500)) debuglog::log("[AIMBOT] fail: list_size=%d", list_size);
            return;
        }

        uint64_t buffer_array = rpm<uint64_t>(list_ptr + offsets::list::buffer());

        if (!addr_valid(buffer_array)) {
            if (allow_log(last_fail_log, 1500)) debuglog::log("[AIMBOT] fail: buffer_array invalid");
            return;
        }

        for (int i = 0; i < list_size; i++) {
            uint64_t enemy = rpm<uint64_t>(buffer_array + offsets::list::entry() + (i * offsets::list::stride()));
            if (!addr_valid(enemy) || enemy == local_player) continue;

            int team = get_prop<int>(enemy, "team");
            if (team == 0) team = rpm<int>(enemy + offsets::player::team());
            if (team == local_team) continue;

            int health = get_prop<int>(enemy, "health");
            if (health <= 0) continue;

            if (cfg::rage::visible_check && !is_visible(enemy)) continue;

            int bone = offsets::skeleton::head();
            switch (cfg::rage::hitbox) {
                case 1: bone = offsets::skeleton::neck(); break;
                case 2: bone = offsets::skeleton::spine(); break;
                case 3: bone = offsets::skeleton::hip(); break;
            }

            Vector3 bone_pos = get_bone_position(enemy, bone);
            if (bone_pos.x == 0 && bone_pos.z == 0) continue;

            float distance3d = (bone_pos - cam_pos).magnitude();
            if (cfg::rage::max_distance > 0.0f && distance3d > cfg::rage::max_distance) continue;

            ImVec2 screen_pos;
            if (world_to_screen(bone_pos, view_matrix, screen_pos)) {
                float dx = screen_pos.x - (g_sw / 2.0f);
                float dy = screen_pos.y - (g_sh / 2.0f);
                float screen_dist = sqrtf(dx * dx + dy * dy);

                if (cfg::rage::fov_check && screen_dist > (cfg::rage::fov_radius * 1.5f)) continue;

                if (screen_dist < best_screen_dist) {
                    best_screen_dist = screen_dist;
                    best_target = enemy;
                    best_target_pos = bone_pos;
                }
            }
        }

        if (best_target) {
            Vector3 direction = best_target_pos - cam_pos;
            float distance = direction.magnitude();
            
            if (distance > 0.001f) {
                float target_pitch = -asinf(direction.y / distance) * Rad2Deg1;
                float target_yaw = atan2f(direction.x, direction.z) * Rad2Deg1;
                
                while (target_yaw > 180.0f) target_yaw -= 360.0f;
                while (target_yaw < -180.0f) target_yaw += 360.0f;

                float pitch_delta = target_pitch - current_pitch;
                float yaw_delta = target_yaw - current_yaw;
                while (yaw_delta > 180.0f) yaw_delta -= 360.0f;
                while (yaw_delta < -180.0f) yaw_delta += 360.0f;

                // Step-based Smoothing from Functions.h
                float smooth = cfg::rage::smooth;
                float smooth_factor = 1.0f;

                if (smooth > 0.1f) {
                    if (smooth <= 1.0f) smooth_factor = 0.7f + (0.3f * smooth);
                    else if (smooth <= 5.0f) smooth_factor = 0.2f + (0.5f * (5.0f - smooth)) / 4.0f;
                    else smooth_factor = 0.2f * (1.0f - ((smooth - 5.0f) / 15.0f)) + 0.01f * ((smooth - 5.0f) / 15.0f);
                    
                    float deltaLength = sqrtf(pitch_delta * pitch_delta + yaw_delta * yaw_delta);
                    if (deltaLength > 10.0f) smooth_factor *= 0.7f;
                    else if (deltaLength < 2.0f) smooth_factor *= 0.9f;
                }

                float result_pitch = current_pitch + (pitch_delta * smooth_factor);
                float result_yaw = current_yaw + (yaw_delta * smooth_factor);
                
                result_pitch = std::clamp(result_pitch, -89.0f, 89.0f);
                while (result_yaw > 180.0f) result_yaw -= 360.0f;
                while (result_yaw < -180.0f) result_yaw += 360.0f;

                wpm<float>(aiming_data + offsets::aim::pitch(), result_pitch);
                wpm<float>(aiming_data + offsets::aim::yaw(), result_yaw);
                wpm<float>(aiming_data + offsets::aim::pitch_res(), result_pitch);
                wpm<float>(aiming_data + offsets::aim::yaw_res(), result_yaw);

                last_pitch = result_pitch;
                last_yaw = result_yaw;

                if (allow_log(last_target_log, 1500)) {
                    debuglog::log("[AIMBOT] lock dist3d=%.2f screen=%.2f pitch=%.2f yaw=%.2f smooth=%.2f",
                                  distance, best_screen_dist, result_pitch, result_yaw, cfg::rage::smooth);
                }
            }
        } else {
            last_pitch = current_pitch;
            last_yaw = current_yaw;
            if (allow_log(last_no_target_log, 2500)) debuglog::log("[AIMBOT] no target");
        }
    }
}
