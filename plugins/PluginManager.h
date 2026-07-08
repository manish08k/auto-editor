#pragma once
#include "IPlugin.h"
#include "EffectRegistry.h"
#include <vector>
#include <string>
#include <memory>

namespace hs {

// Discovers and dynamically loads plugin libraries from a directory
// (dlopen/LoadLibrary under the hood), resolving hs_createPlugin /
// hs_destroyPlugin per the IPlugin ABI, then calling onLoad() so the
// plugin can register its effects/tools into the shared EffectRegistry.
class PluginManager {
public:
    struct LoadedPlugin {
        void* libraryHandle;
        IPlugin* instance;
        DestroyPluginFn destroyFn;
    };

    ~PluginManager();

    bool loadPlugin(const std::string& sharedLibraryPath);
    void loadAllFromDirectory(const std::string& directoryPath);
    void unloadAll();

    const std::vector<LoadedPlugin>& loadedPlugins() const { return m_plugins; }

private:
    std::vector<LoadedPlugin> m_plugins;
};

} // namespace hs
