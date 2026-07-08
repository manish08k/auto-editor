#include "SettingsManager.h"
#include "Logger.h"
#include <fstream>

namespace hs {

SettingsManager::SettingsManager(std::string configFilePath)
    : m_configFilePath(std::move(configFilePath)) {
    m_data = nlohmann::json::object();
}

void SettingsManager::load() {
    std::ifstream in(m_configFilePath);
    if (!in.is_open()) return; // first run: defaults apply
    try {
        in >> m_data;
    } catch (const std::exception& e) {
        Log::warn("Could not parse settings file, using defaults: {}", e.what());
        m_data = nlohmann::json::object();
    }
}

void SettingsManager::save() const {
    std::ofstream out(m_configFilePath);
    if (!out.is_open()) {
        Log::error("Could not write settings file: {}", m_configFilePath);
        return;
    }
    out << m_data.dump(2);
}

} // namespace hs
