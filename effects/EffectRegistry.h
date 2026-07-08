#pragma once
#include "IEffect.h"
#include <memory>
#include <functional>
#include <unordered_map>
#include <string>
#include <vector>

namespace hs {

// Factory + lookup table for all built-in and plugin-registered effects.
// The Plugin System (spec section) registers additional effects here at
// load time via registerEffect().
class EffectRegistry {
public:
    static EffectRegistry& instance();

    void registerEffect(const std::string& name, std::function<std::unique_ptr<IEffect>()> factory);
    std::unique_ptr<IEffect> create(const std::string& name) const;
    std::vector<std::string> availableEffects() const;

private:
    EffectRegistry();
    std::unordered_map<std::string, std::function<std::unique_ptr<IEffect>()>> m_factories;
};

} // namespace hs
