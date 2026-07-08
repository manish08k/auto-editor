#include "PluginManager.h"
#include "Logger.h"
#include <filesystem>

#if defined(_WIN32)
  #include <windows.h>
#else
  #include <dlfcn.h>
#endif

namespace hs {

bool PluginManager::loadPlugin(const std::string& path) {
#if defined(_WIN32)
    HMODULE handle = LoadLibraryA(path.c_str());
    if (!handle) { Log::error("Failed to load plugin: {}", path); return false; }
    auto create = reinterpret_cast<CreatePluginFn>(GetProcAddress(handle, "hs_createPlugin"));
    auto destroy = reinterpret_cast<DestroyPluginFn>(GetProcAddress(handle, "hs_destroyPlugin"));
#else
    void* handle = dlopen(path.c_str(), RTLD_NOW);
    if (!handle) { Log::error("Failed to load plugin: {} ({})", path, dlerror()); return false; }
    auto create = reinterpret_cast<CreatePluginFn>(dlsym(handle, "hs_createPlugin"));
    auto destroy = reinterpret_cast<DestroyPluginFn>(dlsym(handle, "hs_destroyPlugin"));
#endif

    if (!create || !destroy) {
        Log::error("Plugin missing required symbols: {}", path);
        return false;
    }

    IPlugin* instance = create();
    instance->onLoad(EffectRegistry::instance());
    m_plugins.push_back({handle, instance, destroy});
    Log::info("Loaded plugin '{}' v{}", instance->name(), instance->version());
    return true;
}

void PluginManager::loadAllFromDirectory(const std::string& directoryPath) {
    if (!std::filesystem::exists(directoryPath)) return;
    for (const auto& entry : std::filesystem::directory_iterator(directoryPath)) {
        auto ext = entry.path().extension().string();
#if defined(_WIN32)
        if (ext == ".dll") loadPlugin(entry.path().string());
#elif defined(__APPLE__)
        if (ext == ".dylib") loadPlugin(entry.path().string());
#else
        if (ext == ".so") loadPlugin(entry.path().string());
#endif
    }
}

void PluginManager::unloadAll() {
    for (auto& plugin : m_plugins) {
        plugin.instance->onUnload();
        plugin.destroyFn(plugin.instance);
#if defined(_WIN32)
        FreeLibrary(static_cast<HMODULE>(plugin.libraryHandle));
#else
        dlclose(plugin.libraryHandle);
#endif
    }
    m_plugins.clear();
}

PluginManager::~PluginManager() { unloadAll(); }

} // namespace hs
