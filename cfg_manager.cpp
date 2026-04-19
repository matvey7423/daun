#include "cfg_manager.hpp"
#include "cfg.hpp"
#include <fstream>
#include <sstream>
#include <map>
#include <unistd.h>

namespace cfg_manager {

static std::string vec4_to_str(const ImVec4& v) {
    char buf[128];
    snprintf(buf, sizeof(buf), "%.3f,%.3f,%.3f,%.3f", v.x, v.y, v.z, v.w);
    return std::string(buf);
}

static ImVec4 str_to_vec4(const std::string& s) {
    float x, y, z, w;
    if (sscanf(s.c_str(), "%f,%f,%f,%f", &x, &y, &z, &w) == 4) {
        return ImVec4(x, y, z, w);
    }
    return ImVec4(1, 1, 1, 1);
}

std::string get_config_path(const std::string& filename) {
    char p[512];
    ssize_t len = readlink("/proc/self/exe", p, sizeof(p) - 1);
    if (len != -1) {
        p[len] = '\0';
        std::string s(p);
        size_t pos = s.find_last_of('/');
        if (pos != std::string::npos) {
            return s.substr(0, pos + 1) + filename;
        }
    }
    return "/data/local/tmp/" + filename;
}

void save(const std::string& filename) {
    std::string path = get_config_path(filename);
    std::ofstream out(path);
    if (!out.is_open()) return;

    // RAGE
    out << "rage_enabled=" << cfg::rage::enabled << "\n";
    out << "rage_vischeck=" << cfg::rage::visible_check << "\n";
    out << "rage_fovcheck=" << cfg::rage::fov_check << "\n";
    out << "rage_fov=" << cfg::rage::fov_radius << "\n";
    out << "rage_dist=" << cfg::rage::max_distance << "\n";
    out << "rage_smooth=" << cfg::rage::smooth << "\n";
    out << "rage_hitbox=" << cfg::rage::hitbox << "\n";
    out << "rage_draw_fov=" << cfg::rage::draw_fov << "\n";
    out << "rage_fov_col=" << vec4_to_str(cfg::rage::fov_color) << "\n";

    // ESP
    out << "esp_box=" << cfg::esp::box << "\n";
    out << "esp_name=" << cfg::esp::name << "\n";
    out << "esp_hp=" << cfg::esp::health << "\n";
    out << "esp_dist=" << cfg::esp::distance << "\n";
    out << "esp_lines=" << cfg::esp::snaplines << "\n";
    out << "esp_wep=" << cfg::esp::weapon_icon << "\n";
    out << "esp_fill=" << cfg::esp::filled_box << "\n";
    out << "esp_team=" << cfg::esp::team_check << "\n";
    out << "esp_skel=" << cfg::esp::skeleton << "\n";
    out << "esp_head=" << cfg::esp::head_circle << "\n";
    
    // COLORS
    out << "col_box=" << vec4_to_str(cfg::esp::box_col) << "\n";
    out << "col_name=" << vec4_to_str(cfg::esp::name_col) << "\n";
    out << "col_hp=" << vec4_to_str(cfg::esp::health_col) << "\n";
    out << "col_snap=" << vec4_to_str(cfg::esp::snaplines_col) << "\n";
    
    // CROSSHAIR
    out << "xhair_enable=" << cfg::crosshair::enable << "\n";
    out << "xhair_type=" << cfg::crosshair::type << "\n";
    out << "xhair_size=" << cfg::crosshair::size << "\n";
    out << "xhair_col=" << vec4_to_str(cfg::crosshair::color) << "\n";

    out.close();
}

void load(const std::string& filename) {
    std::string path = get_config_path(filename);
    std::ifstream in(path);
    if (!in.is_open()) return;

    std::string line;
    while (std::getline(in, line)) {
        size_t pos = line.find('=');
        if (pos == std::string::npos) continue;
        
        std::string key = line.substr(0, pos);
        std::string val = line.substr(pos + 1);

        if (key == "rage_enabled") cfg::rage::enabled = (std::stoi(val) != 0);
        else if (key == "rage_vischeck") cfg::rage::visible_check = (std::stoi(val) != 0);
        else if (key == "rage_fovcheck") cfg::rage::fov_check = (std::stoi(val) != 0);
        else if (key == "rage_fov") cfg::rage::fov_radius = std::stof(val);
        else if (key == "rage_dist") cfg::rage::max_distance = std::stof(val);
        else if (key == "rage_smooth") cfg::rage::smooth = std::stof(val);
        else if (key == "rage_hitbox") cfg::rage::hitbox = std::stoi(val);
        else if (key == "rage_draw_fov") cfg::rage::draw_fov = (std::stoi(val) != 0);
        else if (key == "rage_fov_col") cfg::rage::fov_color = str_to_vec4(val);
        
        else if (key == "esp_box") cfg::esp::box = (std::stoi(val) != 0);
        else if (key == "esp_name") cfg::esp::name = (std::stoi(val) != 0);
        else if (key == "esp_hp") cfg::esp::health = (std::stoi(val) != 0);
        else if (key == "esp_dist") cfg::esp::distance = (std::stoi(val) != 0);
        else if (key == "esp_lines") cfg::esp::snaplines = (std::stoi(val) != 0);
        else if (key == "esp_wep") cfg::esp::weapon_icon = (std::stoi(val) != 0);
        else if (key == "esp_fill") cfg::esp::filled_box = (std::stoi(val) != 0);
        else if (key == "esp_team") cfg::esp::team_check = (std::stoi(val) != 0);
        else if (key == "esp_skel") cfg::esp::skeleton = (std::stoi(val) != 0);
        else if (key == "esp_head") cfg::esp::head_circle = (std::stoi(val) != 0);
        
        else if (key == "col_box") cfg::esp::box_col = str_to_vec4(val);
        else if (key == "col_name") cfg::esp::name_col = str_to_vec4(val);
        else if (key == "col_hp") cfg::esp::health_col = str_to_vec4(val);
        else if (key == "col_snap") cfg::esp::snaplines_col = str_to_vec4(val);
        
        else if (key == "xhair_enable") cfg::crosshair::enable = (std::stoi(val) != 0);
        else if (key == "xhair_type") cfg::crosshair::type = std::stoi(val);
        else if (key == "xhair_size") cfg::crosshair::size = std::stof(val);
        else if (key == "xhair_col") cfg::crosshair::color = str_to_vec4(val);
    }
    in.close();
}

}
