#include "functions.hpp"
#include "../game/game.hpp"
#include "../ui/cfg.hpp"
#include <chrono>

namespace functions {

    bool is_knife(int weapon_id) { return weapon_id >= 70; }
    bool is_grenade_or_bomb(int weapon_id) {
        return (weapon_id >= 91 && weapon_id <= 99) || weapon_id == 6 || weapon_id == 48;
    }

    template<typename T>
    void set_prop(uint64_t player, const char* tag, T value) {
        uint64_t photon = rpm<uint64_t>(player + offsets::player::photon_player()); 
        if (!addr_valid(photon)) return;
        uint64_t props = rpm<uint64_t>(photon + offsets::photon::properties()); 
        if (!addr_valid(props)) return;
        int size = rpm<int>(props + offsets::photon::properties_count()); 
        uint64_t entries = rpm<uint64_t>(props + offsets::photon::properties_list()); 
        if (!addr_valid(entries)) return;
        for (int i = 0; i < size; i++) {
            uint64_t k_ptr = rpm<uint64_t>(entries + offsets::photon::prop_key() + (offsets::photon::prop_stride() * i));
            uint64_t v_ptr = rpm<uint64_t>(entries + offsets::photon::prop_value() + (offsets::photon::prop_stride() * i));
            if (addr_valid(k_ptr) && addr_valid(v_ptr)) {
                int len = rpm<int>(k_ptr + 0x10);
                if (len > 0 && len < 64) {
                    char16_t keyBuf[64] = { 0 };
                    mem_read(k_ptr + 0x14, keyBuf, len * 2);
                    bool match = true;
                    for (int j = 0; tag[j] != '\0'; j++) {
                        if (keyBuf[j] != (char16_t)tag[j]) { match = false; break; }
                    }
                    if (match) {
                        wpm<T>(v_ptr + offsets::photon::value_data(), value); 
                        return;
                    }
                }
            }
        }
    }

    uint64_t get_local() noexcept {
        uint64_t pm = get_player_manager();
        if (!addr_valid(pm)) return 0;
        return rpm<uint64_t>(pm + offsets::manager::local()); 
    }

    uint64_t get_gun_ctrl(uint64_t local) noexcept {
        uint64_t weaponry = rpm<uint64_t>(local + offsets::player::weaponry_controller()); 
        if (!addr_valid(weaponry)) return 0;
        return rpm<uint64_t>(weaponry + offsets::weapon::controller()); 
    }

    void strafe() noexcept {
        if (!cfg::misc::strafe) return;
        uint64_t local = get_local(); if (!addr_valid(local)) return;
        uint64_t movement = rpm<uint64_t>(local + offsets::player::movement_controller()); if (!addr_valid(movement)) return;
        uint64_t trans_params = rpm<uint64_t>(movement + offsets::movement::translation_parameters()); if (!addr_valid(trans_params)) return;
        wpm<float>(trans_params + 0x34, cfg::misc::strafe_speed);
        wpm<float>(trans_params + 0x38, cfg::misc::strafe_speed);
    }

    void air_jump() noexcept {
        if (!cfg::misc::air_jump) return;
        uint64_t local = get_local(); if (!addr_valid(local)) return;
        uint64_t character = rpm<uint64_t>(local + offsets::movement::character()); 
        if (!addr_valid(character)) return;
        uint64_t ptr = rpm<uint64_t>(character + offsets::movement::character_ptr()); 
        if (!addr_valid(ptr)) return;
        wpm<uint8_t>(ptr + offsets::movement::jump_state(), 4); 
    }

    void invisible() noexcept {
        if (!cfg::exploits::invisible) return;
        uint64_t local = get_local(); if (!addr_valid(local)) return;
        uint64_t weaponry = rpm<uint64_t>(local + offsets::player::weaponry_controller()); 
        if (addr_valid(weaponry)) wpm<int>(weaponry + 0x80, 10);
    }

    void fast_knife() noexcept {
        if (!cfg::exploits::fast_knife) return;
        uint64_t local = get_local(); if (!addr_valid(local)) return;
        uint64_t gun_ctrl = get_gun_ctrl(local); if (!addr_valid(gun_ctrl)) return;
        wpm<float>(gun_ctrl + offsets::weapon::fire_delay(), 0.0f);
        wpm<float>(gun_ctrl + offsets::weapon::fire_delay() + 4, 0.0f);
    }

    void godmode() noexcept {
        if (!cfg::exploits::godmode) return;
        uint64_t local = get_local(); if (!addr_valid(local)) return;
        wpm<bool>(local + 0xB0, true);
        wpm<bool>(local + 0xB1, true);
    }

    void infinity_ammo() noexcept {
        if (!cfg::exploits::infinity_ammo) return;
        uint64_t local = get_local(); if (!addr_valid(local)) return;
        uint64_t gun_ctrl = get_gun_ctrl(local); if (!addr_valid(gun_ctrl)) return;
        wpm<int>(gun_ctrl + offsets::weapon::ammo_mag(), 999);
        wpm<int>(gun_ctrl + offsets::weapon::ammo_res(), 999);
    }

    void wallshot() noexcept {
        if (!cfg::exploits::wallshot) return;
        uint64_t local = get_local(); if (!addr_valid(local)) return;
        uint64_t gun_ctrl = get_gun_ctrl(local); if (!addr_valid(gun_ctrl)) return;
        uint64_t weaponParams = rpm<uint64_t>(gun_ctrl + offsets::weapon::wallshot_params()); 
        if (addr_valid(weaponParams)) {
            wpm<bool>(weaponParams + 0x264, false); 
            wpm<float>(weaponParams + 0x268, 9999.0f); 
        }
    }

    void no_recoil() noexcept {
        if (!cfg::misc::no_recoil) return;
        uint64_t local = get_local(); if (!addr_valid(local)) return;
        uint64_t gun_ctrl = get_gun_ctrl(local); if (!addr_valid(gun_ctrl)) return;
        uint64_t recoildata = rpm<uint64_t>(gun_ctrl + 0x158);
        if (addr_valid(recoildata)) {
            wpm<float>(recoildata + 0x10, 0.0f); 
            wpm<float>(recoildata + 0x14, 0.0f); 
        }
        wpm<float>(gun_ctrl + 0x238, 0.0f);
        wpm<float>(gun_ctrl + 0x23C, 0.0f);
        wpm<float>(gun_ctrl + 0x240, 0.0f);
    }

    void crouch_speed() noexcept {}
    void score_hack() noexcept {}

    void move_before_timer() noexcept {
        if (!cfg::exploits::move_before_timer) return;
        uint64_t gc_type = rpm<uint64_t>(proc::lib + offsets::base::game_controller());
        if (!addr_valid(gc_type)) return;
        uint64_t static_fields = rpm<uint64_t>(gc_type + 0xB8); if (!addr_valid(static_fields)) return;
        uint64_t gc = rpm<uint64_t>(static_fields + 0x8); if (!addr_valid(gc)) return;
        uint64_t controls = rpm<uint64_t>(gc + 0x2A0); if (!addr_valid(controls)) return;
        auto clear_hs = [](uint64_t hs) { if (addr_valid(hs)) wpm<int32_t>(hs + 0x20, -1); };
        clear_hs(rpm<uint64_t>(controls + 0x68));
        clear_hs(rpm<uint64_t>(controls + 0x70));
        clear_hs(rpm<uint64_t>(controls + 0x78));
    }

    void tick() noexcept {
        move_before_timer(); strafe(); air_jump(); invisible();
        fast_knife(); godmode(); infinity_ammo(); wallshot(); no_recoil();
    }
}
