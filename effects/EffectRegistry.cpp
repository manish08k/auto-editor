#include "EffectRegistry.h"
#include "BlurEffect.h"
#include "ColorCorrectionEffect.h"
#include "VignetteEffect.h"

namespace hs {

EffectRegistry::EffectRegistry() {
    registerEffect("Blur", [] { return std::make_unique<BlurEffect>(); });
    registerEffect("ColorCorrection", [] { return std::make_unique<ColorCorrectionEffect>(); });
    registerEffect("Vignette", [] { return std::make_unique<VignetteEffect>(); });
    // Sharpen, Glow, Noise, MotionBlur, Border, Shadow, Curves, LUT,
    // WhiteBalance follow the same IEffect pattern — add here as implemented.
}

EffectRegistry& EffectRegistry::instance() {
    static EffectRegistry registry;
    return registry;
}

void EffectRegistry::registerEffect(const std::string& name,
                                     std::function<std::unique_ptr<IEffect>()> factory) {
    m_factories[name] = std::move(factory);
}

std::unique_ptr<IEffect> EffectRegistry::create(const std::string& name) const {
    auto it = m_factories.find(name);
    if (it == m_factories.end()) return nullptr;
    return it->second();
}

std::vector<std::string> EffectRegistry::availableEffects() const {
    std::vector<std::string> names;
    names.reserve(m_factories.size());
    for (const auto& [name, factory] : m_factories) names.push_back(name);
    return names;
}

} // namespace hs
