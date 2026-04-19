#pragma once

#include "../protect/oxorany.hpp"
#include <cstdint>

// Synced with root offsets/dump.cs + offsets/script.json (Il2CppDumper TypeInfo RVAs)
namespace offsets {
    namespace base {
        // ScriptMetadata: Axlebolt.Standoff.Player.PlayerManager_TypeInfo
        inline uint64_t player_manager()    { return oxorany(168505992); }
        // ScriptMetadata: Axlebolt.Standoff.Game.GameController_TypeInfo
        inline uint64_t game_controller()   { return oxorany(168480528); }
    }
    namespace manager {
        inline int ptr1()       { return oxorany(0xB8); }
        inline int ptr2()       { return oxorany(0x0); }
        inline int ptr3()       { return oxorany(0x0); }
        inline int local()      { return oxorany(0x68); }
        inline int list()       { return oxorany(0x28); }
        inline int list_size()  { return oxorany(0x20); }
    }
    namespace list {
        inline int buffer()     { return oxorany(0x18); }
        inline int entry()      { return oxorany(0x30); } 
        inline int stride()     { return oxorany(0x18); }
    }
    namespace player {
        // PlayerController (dump.cs): bot cnvf @ 0x79
        inline int team()                   { return oxorany(0x79); }
        inline int movement_controller()    { return oxorany(0x98); }
        inline int main_camera()            { return oxorany(0xE0); }
        inline int photon_view()            { return oxorany(0x148); }
        inline int photon_player()          { return oxorany(0x158); }
        // AimController @0x80, WeaponryController @0x88, PlayerOcclusionController @0xB0
        inline int weaponry_controller()    { return oxorany(0x88); }
        inline int aim_controller()         { return oxorany(0x80); }
        inline int occlusion_controller()   { return oxorany(0xB0); }
        // PlayerCharacterView cnuy @0x48 (body / biped)
        inline int character_view()         { return oxorany(0x48); }
    }
    namespace weapon {
        // WeaponryController: WeaponController <cobi> @0xA0
        inline int controller()       { return oxorany(0xA0); }
        inline int parameters()       { return oxorany(0xA8); }
        // WeaponController: WeaponParameters <cszl> @0xA8
        inline int wallshot_params()  { return oxorany(0xA8); }
        // GunController: GunParameters <ctie> @0x160 (pointer); fast_knife still targets this slot
        inline int fire_delay()       { return oxorany(0x160); }
        // WeaponController: magazine / reserve ints
        inline int ammo_mag()         { return oxorany(0xA0); }
        inline int ammo_res()         { return oxorany(0xA4); }
        inline int gun_parameters()   { return oxorany(0x160); }
        inline int id()               { return oxorany(0x18); }
    }
    namespace transform {
        inline int data()       { return oxorany(0xB0); }
        inline int position()   { return oxorany(0x44); }
    }
    namespace camera {
        // PlayerMainCamera: Transform cnxp @0x38
        inline int transform()  { return oxorany(0x38); }
        inline int ptr()        { return oxorany(0x10); }
        inline int matrix()     { return oxorany(0x100); }
    }
    namespace aim {
        // AimController: rr aimingData @0x90; rr: cpax pitch @0x10, cpay yaw @0x14
        inline int aiming_data()  { return oxorany(0x90); }
        inline int pitch()        { return oxorany(0x10); }
        inline int yaw()          { return oxorany(0x14); }
        inline int pitch_res()    { return oxorany(0x10); }
        inline int yaw_res()      { return oxorany(0x14); }
    }
    namespace occlusion {
        inline int visibility_state() { return oxorany(0x34); }
        inline int occlusion_state()  { return oxorany(0x38); }
    }
    namespace photon {
        inline int name()               { return oxorany(0x20); }
        inline int properties()         { return oxorany(0x38); }
        inline int properties_count()   { return oxorany(0x20); }
        inline int properties_list()    { return oxorany(0x18); }
        inline int prop_key()           { return oxorany(0x28); }
        inline int prop_value()         { return oxorany(0x30); }
        inline int prop_stride()        { return oxorany(0x18); }
        inline int value_data()         { return oxorany(0x10); }
        inline int lag_state()          { return oxorany(0x50); } 
    }
    namespace movement {
        inline int translation_parameters() { return oxorany(0xA8); }
        inline int transform_data()         { return oxorany(0xB0); }
        inline int character()              { return oxorany(0xF0); }
        inline int character_ptr()          { return oxorany(0x10); }
        inline int jump_state()             { return oxorany(0xCC); }
        inline int crouch_parameters()      { return oxorany(0x48); } 
    }
    namespace skeleton {
        // PlayerCharacterView: BipedMap <cnuv> @0x48
        inline int biped_map()          { return oxorany(0x48); }
        inline int head()                { return oxorany(0x20); }
        inline int neck()                { return oxorany(0x28); }
        inline int spine()               { return oxorany(0x30); }
        inline int spine1()              { return oxorany(0x38); }
        inline int spine2()              { return oxorany(0x40); }
        inline int left_shoulder()       { return oxorany(0x48); }
        inline int left_elbow()          { return oxorany(0x58); }
        inline int left_hand()           { return oxorany(0x60); }
        inline int right_shoulder()      { return oxorany(0x68); }
        inline int right_elbow()         { return oxorany(0x78); }
        inline int right_hand()          { return oxorany(0x80); }
        inline int hip()                 { return oxorany(0x88); }
        inline int left_thigh()          { return oxorany(0x90); }
        inline int left_knee()           { return oxorany(0x98); }
        inline int left_foot()           { return oxorany(0xA0); }
        inline int right_thigh()         { return oxorany(0xB0); }
        inline int right_knee()          { return oxorany(0xB8); }
        inline int right_foot()          { return oxorany(0xC0); }
        
        inline int transform_object()    { return oxorany(0x10); }
        inline int matrix_ptr()          { return oxorany(0x38); }
        inline int index()               { return oxorany(0x40); }
        inline int matrix_list()         { return oxorany(0x18); }
        inline int matrix_indices()      { return oxorany(0x20); }
    }
}
