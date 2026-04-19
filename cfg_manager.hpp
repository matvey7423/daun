#pragma once
#include <string>

namespace cfg_manager {
    void save(const std::string& filename);
    void load(const std::string& filename);
    std::string get_config_path(const std::string& filename);
}
