#pragma once

#include "../other/memory.hpp"
#include "offsets.hpp"
#include <stdint.h>

struct matrix {
    float m11, m12, m13, m14;
    float m21, m22, m23, m24;
    float m31, m32, m33, m34;
    float m41, m42, m43, m44;

    float operator[](int i) const {
        const float* arr = &m11;
        return arr[i];
    }
};

template<typename T = uint64_t>
inline T get_static(uint64_t type_offset) noexcept {
    if (proc::lib == 0) return 0;
    uint64_t cls = rpm<uint64_t>(proc::lib + type_offset);
    if (!cls) return 0;
    uint64_t static_fields = rpm<uint64_t>(cls + offsets::manager::ptr1());
    if (!static_fields) return 0;
    uint64_t instance_ptr = rpm<uint64_t>(static_fields + offsets::manager::ptr2());
    if (!instance_ptr) return 0;
    return rpm<T>(instance_ptr + offsets::manager::ptr3());
}

inline uint64_t get_player_manager() noexcept {
    return get_static(offsets::base::player_manager());
}

template<typename T>
inline T get_prop(uint64_t player, const char* name_tag) noexcept {
    if (!player) return T{};

    uint64_t photon = rpm<uint64_t>(player + offsets::player::photon_player());
    if (!photon) return T{};

    uint64_t properties = rpm<uint64_t>(photon + offsets::photon::properties());
    if (!properties) return T{};

    uint64_t entries_list = rpm<uint64_t>(properties + offsets::photon::properties_list());
    int count = rpm<int>(properties + offsets::photon::properties_count());

    if (!entries_list || count <= 0) return T{};

    for (int i = 0; i < count; i++) {
        uint64_t entry_key_ptr = rpm<uint64_t>(entries_list + offsets::photon::prop_key() + (i * offsets::photon::prop_stride()));
        if (!entry_key_ptr) continue;

        // Читаем длину Unity String
        int length = rpm<int>(entry_key_ptr + 0x10);
        if (length <= 0 || length > 64) continue;

        // Читаем саму строку (UTF-16)
        char16_t key[64]; // Нам хватит для тегов
        mem_read(entry_key_ptr + 0x14, key, length * 2);
        
        // Преобразуем в простую строку для сравнения
        char key_simple[64];
        for (int j = 0; j < length; j++) key_simple[j] = (char)key[j];
        key_simple[length] = '\0';

        if (strstr(key_simple, name_tag)) {
            uint64_t value_obj = rpm<uint64_t>(entries_list + offsets::photon::prop_value() + (i * offsets::photon::prop_stride()));
            if (!value_obj) continue;
            return rpm<T>(value_obj + offsets::photon::value_data());
        }
    }
    return T{};
}
