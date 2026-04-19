#pragma once

#include "game.hpp"
#include "offsets.hpp"
#include "../other/vector3.h"
#include "../other/string.h"
#include <cstring>
#include <string>

namespace player {

    inline Vector3 position(uint64_t p) noexcept {
        uint64_t MovementController = rpm<uint64_t>(p + offsets::player::movement_controller());
        if (!MovementController) return Vector3(0, 0, 0);

        uint64_t TransformData = rpm<uint64_t>(MovementController + offsets::transform::data());
        if (!TransformData) return Vector3(0, 0, 0);

        return rpm<Vector3>(TransformData + offsets::transform::position());
    }

    inline uint64_t photon_ptr(uint64_t p) noexcept {
        return rpm<uint64_t>(p + offsets::player::photon_player());
    }

    template<typename T>
    inline T property(uint64_t p, const char* tag) noexcept {
        T result{};
        uint64_t PhotonPlayer = photon_ptr(p);
        if (!PhotonPlayer) return result;

        uint64_t PropertiesRegistry = rpm<uint64_t>(PhotonPlayer + offsets::photon::properties());
        if (!PropertiesRegistry) return result;

        int Count = rpm<int>(PropertiesRegistry + offsets::photon::properties_count());
        uint64_t PropertiesList = rpm<uint64_t>(PropertiesRegistry + offsets::photon::properties_list());

        for (int i = 0; i < Count; i++) {
            uint64_t Key = rpm<uint64_t>(PropertiesList + offsets::photon::prop_key() + offsets::photon::prop_stride() * i);
            uint64_t Value = rpm<uint64_t>(PropertiesList + offsets::photon::prop_value() + offsets::photon::prop_stride() * i);

            if (!Key) continue;

            std::string KeyString = rpm<read_string>(Key).as_utf8();
            if (strstr(KeyString.c_str(), tag)) {
                result = rpm<T>(Value + offsets::photon::value_data());
                break;
            }
        }

        return result;
    }

    inline int health(uint64_t p) noexcept {
        return property<int>(p, oxorany("health"));
    }

    inline read_string name(uint64_t p) noexcept {
        uint64_t PhotonPlayer = photon_ptr(p);
        if (!PhotonPlayer) return {};
        return rpm<read_string>(rpm<uint64_t>(PhotonPlayer + offsets::photon::name()));
    }

    inline matrix view_matrix(uint64_t p) noexcept {
        uint64_t PlayerMainCamera = rpm<uint64_t>(p + offsets::player::main_camera());
        if (!PlayerMainCamera) return {};

        uint64_t CameraTransform = rpm<uint64_t>(PlayerMainCamera + offsets::camera::transform());
        if (!CameraTransform) return {};

        uint64_t CameraMatrix = rpm<uint64_t>(CameraTransform + offsets::camera::ptr());
        if (!CameraMatrix) return {};

        return rpm<matrix>(CameraMatrix + offsets::camera::matrix());
    }

}
