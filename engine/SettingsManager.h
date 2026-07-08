#pragma once
#include <nlohmann/json.hpp>
#include <string>

namespace hs {

// Persists application-level preferences (theme, keyboard shortcuts,
// default export profile, proxy-editing toggle, workspace layout) to a
// JSON file in the user's config directory.
class SettingsManager {
public:
    explicit SettingsManager(std::string configFilePath);

    void load();
    void save() const;

    template <typename T>
    T get(const std::string& key, T defaultValue) const {
        return m_data.value(key, defaultValue);
    }

    template <typename T>
    void set(const std::string& key, T value) {
        m_data[key] = value;
    }

private:
    std::string m_configFilePath;
    nlohmann::json m_data;
};

} // namespace hs
