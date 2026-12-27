#pragma once

#include <span>
#include <string_view>

#include <engine/EffectDesign.h>

namespace editor
{
    // A ready-made effect to begin with and change
    struct StarterEffect
    {
        std::string_view name; // As it's typed
        const char* pLabel;
        const char* pHelp;
        bool isOnce; // Rather than something that goes on
        const char* pText; // As in a file
    };

    std::span<const StarterEffect> listStarterEffects();
    // Null when there's none by that name, or label
    const StarterEffect* findStarterEffect(std::string_view name);
    engine::EffectDesign readStarter(const StarterEffect& starter);

    // A layer to add to an effect, which is one of those of a ready-made one
    struct StarterLayer
    {
        std::string_view name;
        const char* pLabel;
        std::string_view effect{};
        std::size_t layer = 0;
    };
    std::span<const StarterLayer> listStarterLayers();
    engine::ParticleSettings readStarter(const StarterLayer& starter);
}
