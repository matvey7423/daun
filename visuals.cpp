#include "visuals.hpp"
#include "../game/game.hpp"
#include "../game/math.hpp"
#include "../game/player.hpp"
#include "../game/offsets.hpp"
#include "../other/debug_log.hpp"
#include "../ui/theme/theme.hpp"
#include "../ui/cfg.hpp"
#include "imgui.h"
#include <cmath>
#include <algorithm>
#include <chrono>

Vector3 GetTransformPosition(uint64_t transform) {
    Vector3 r = {0, 0, 0};
    uint64_t tObj = rpm<uint64_t>(transform + 0x10); if (!tObj) return r;
    uint64_t mat = rpm<uint64_t>(tObj + 0x38); if (!mat) return r;
    int idx = rpm<int>(tObj + 0x40);
    uint64_t mList = rpm<uint64_t>(mat + 0x18);
    uint64_t mIdx = rpm<uint64_t>(mat + 0x20);
    struct BM { float p[4], r[4], s[4]; };
    BM bM = rpm<BM>(mList + sizeof(BM) * idx);
    r.x = bM.p[0]; r.y = bM.p[1]; r.z = bM.p[2];
    int tIdx = rpm<int>(mIdx + sizeof(int) * idx);
    while(tIdx >= 0) {
        BM pM = rpm<BM>(mList + sizeof(BM) * tIdx);
        float rX=pM.r[0], rY=pM.r[1], rZ=pM.r[2], rW=pM.r[3], sX=r.x*pM.s[0], sY=r.y*pM.s[1], sZ=r.z*pM.s[2];
        r.x = pM.p[0] + sX + (sX*((rY*rY*-2.f)-(rZ*rZ*2.f))) + (sY*((rW*rZ*-2.f)-(rY*rX*-2.f))) + (sZ*((rZ*rX*2.f)-(rW*rY*-2.f)));
        r.y = pM.p[1] + sY + (sX*((rX*rY*2.f)-(rW*rZ*-2.f))) + (sY*((rZ*rZ*-2.f)-(rX*rX*2.f))) + (sZ*((rW*rX*-2.f)-(rZ*rY*-2.f)));
        r.z = pM.p[2] + sZ + (sX*((rW*rY*-2.f)-(rX*rZ*-2.f))) + (sY*((rY*rZ*2.f)-(rW*rX*-2.f))) + (sZ*((rX*rX*-2.f)-(rY*rY*2.f)));
        tIdx = rpm<int>(mIdx + sizeof(int) * tIdx);
    }
    return r;
}

Vector3 GetBonePosition(uint64_t player, uint64_t offset) {
    uint64_t view = rpm<uint64_t>(player + offsets::player::character_view()); if (!view) return Vector3::Zero();
    uint64_t biped = rpm<uint64_t>(view + offsets::skeleton::biped_map()); if (!biped) return Vector3::Zero();
    uint64_t trans = rpm<uint64_t>(biped + offset); if (!trans) return Vector3::Zero();
    return GetTransformPosition(trans);
}

void visuals::draw_crosshair() {
    if (!cfg::crosshair::enable) return;
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    float cx = g_sw * 0.5f, cy = g_sh * 0.5f, sz = cfg::crosshair::size, th = cfg::crosshair::thickness, g = cfg::crosshair::gap;
    ImU32 col = IM_COL32(cfg::crosshair::color.x * 255, cfg::crosshair::color.y * 255, cfg::crosshair::color.z * 255, cfg::crosshair::color.w * 255);
    dl->AddCircleFilled(ImVec2(cx, cy), sz * 0.5f, col);
}

void visuals::draw() {
    if (!game::valid()) return;

    uint64_t PM = get_player_manager(); if (!PM) return;
    uint64_t LP = rpm<uint64_t>(PM + offsets::manager::local()); if (!LP) return;

    matrix VM = player::view_matrix(LP);
    Vector3 LPos = player::position(LP);
    int LTeam = rpm<uint8_t>(LP + offsets::player::team());

    uint64_t PL = rpm<uint64_t>(PM + offsets::manager::list()); if (!PL) return;
    int count = rpm<int>(PL + offsets::manager::list_size());
    uint64_t buff = rpm<uint64_t>(PL + offsets::list::buffer());

    if (count <= 0 || count > 64 || !buff) return;

    for (int i = 0; i < count; i++) {
        uint64_t P = rpm<uint64_t>(buff + offsets::list::entry() + (offsets::list::stride() * i));
        if (!P || P == LP) continue;
        if (rpm<uint8_t>(P + offsets::player::team()) == LTeam) continue;
        
        int hp = player::health(P); if (hp <= 0) continue;
        Vector3 PPos = player::position(P);
        
        ImVec2 sH, sF;
        if (world_to_screen(Vector3(PPos.x, PPos.y + 1.67f, PPos.z), VM, sH) && world_to_screen(PPos, VM, sF)) {
            float bh = fabsf(sF.y - sH.y), bw = bh * 0.25f, cx = (sH.x + sF.x) * 0.5f;
            ImU32 col = IM_COL32(cfg::esp::box_col.x*255, cfg::esp::box_col.y*255, cfg::esp::box_col.z*255, 255);
            if (cfg::esp::box) ImGui::GetBackgroundDrawList()->AddRect(ImVec2(cx-bw, sH.y), ImVec2(cx+bw, sF.y), col);
        }
    }
}

void visuals::draw_text_outlined(ImDrawList* dl, ImFont* font, float size, const ImVec2& pos, ImU32 col, const char* text) {
    dl->AddText(font, size, ImVec2(pos.x + 1, pos.y + 1), IM_COL32(0, 0, 0, 255), text);
    dl->AddText(font, size, ImVec2(pos.x - 1, pos.y - 1), IM_COL32(0, 0, 0, 255), text);
    dl->AddText(font, size, ImVec2(pos.x + 1, pos.y - 1), IM_COL32(0, 0, 0, 255), text);
    dl->AddText(font, size, ImVec2(pos.x - 1, pos.y + 1), IM_COL32(0, 0, 0, 255), text);
    dl->AddText(font, size, pos, col, text);
}
void visuals::dweapon(uint64_t, const ImVec2&, const ImVec2&, float) {}
void visuals::dbox(const ImVec2&, const ImVec2&, float) {}
void visuals::dhp(int, const ImVec2&, const ImVec2&, float, float) {}
void visuals::dnick(const char*, const ImVec2&, float, float, float) {}
void visuals::ddist(float, float, float, float, float) {}
void visuals::dsnaplines(const ImVec2&, const ImVec2&, float) {}
void visuals::dfill(const ImVec2&, const ImVec2&, float) {}
void visuals::dheadcircle(uint64_t, float) {}
void visuals::dskeleton(uint64_t, const matrix&, float) {}
