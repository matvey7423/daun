#pragma once

#include <stdint.h>

namespace functions {
    // Tick function to be called in the main loop
    void tick() noexcept;

    // Feature functions
    void move_before_timer() noexcept;
    void wallshot() noexcept;
    void fake_lag() noexcept;
    void crouch_speed() noexcept;
    void invisible() noexcept;
    void fast_knife() noexcept;
    void godmode() noexcept;
    void infinity_ammo() noexcept;
    void head_scale() noexcept;
    void score_hack() noexcept;
    void strafe() noexcept;
    void air_jump() noexcept;
    void no_recoil() noexcept;
}
