#pragma once
#include <string>

namespace hs {

class EffectRegistry;

// Public ABI every external plugin .so/.dll/.dylib must implement, per the
// spec's Plugin System section (Video/Audio Effects, Exporters, Importers,
// Timeline Tools, Automation Rules). A plugin registers whatever it
// provides during onLoad(); PluginManager owns the plugin's lifetime.
class IPlugin {
public:
    virtual ~IPlugin() = default;
    virtual std::string name() const = 0;
    virtual std::string version() const = 0;
    virtual void onLoad(EffectRegistry& effectRegistry) = 0;
    virtual void onUnload() = 0;
};

// Every plugin shared library exports these two C functions:
//   extern "C" hs::IPlugin* hs_createPlugin();
//   extern "C" void hs_destroyPlugin(hs::IPlugin*);
using CreatePluginFn = IPlugin* (*)();
using DestroyPluginFn = void (*)(IPlugin*);

} // namespace hs
