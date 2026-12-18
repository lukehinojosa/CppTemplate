#include "acoustics/Material.h"

#include <algorithm>
#include <cctype>
#include <cmath>

#include "core/Assert.h"

namespace acoustics
{
    const Bands AIR_TAKES = { 0.0002f, 0.0011f, 0.0067f };

    namespace
    {
        constexpr std::size_t MATERIALS = (std::size_t)Material::COUNT;

        constexpr std::array<const char*, MATERIALS> NAMES = { "stone", "plaster", "wood", "metal", "glass", "cloth", "earth", "water" };

        const std::array<Feel, MATERIALS> FEELS = { {
            { { 0.98f, 0.97f, 0.95f }, { 1e-4f, 1e-5f, 1e-6f }, 0.25f },
            { { 0.88f, 0.94f, 0.94f }, { 4e-3f, 4e-4f, 1e-4f }, 0.15f },
            { { 0.85f, 0.91f, 0.92f }, { 1e-2f, 2e-3f, 4e-4f }, 0.2f },
            { { 0.95f, 0.95f, 0.96f }, { 2e-3f, 2e-4f, 2e-5f }, 0.1f },
            { { 0.80f, 0.92f, 0.97f }, { 6e-3f, 1e-3f, 5e-4f }, 0.05f },
            { { 0.88f, 0.55f, 0.35f }, { 0.7f, 0.45f, 0.2f }, 0.6f },
            { { 0.75f, 0.45f, 0.30f }, { 1e-6f, 1e-7f, 1e-8f }, 0.7f },
            { { 0.99f, 0.98f, 0.97f }, { 1e-3f, 1e-4f, 1e-5f }, 0.1f },
        } };
    }

    const Feel& getFeel(Material material)
    {
        const std::size_t place = (std::size_t)material;
        return FEELS[CORE_ASSERT(place < MATERIALS) ? place : 0];
    }

    Material findMaterial(std::string_view name, Material fallback)
    {
        const auto it = std::find(NAMES.begin(), NAMES.end(), name);
        CORE_ASSERT(fallback < Material::COUNT);
        return it != NAMES.end() ? (Material)(it - NAMES.begin()) : fallback;
    }

    Material guessMaterial(std::string_view name, Material fallback)
    {
        struct Word
        {
            std::string_view part;
            Material material = Material::STONE;
        };
        constexpr std::array<Word, 37> WORDS = { {
            { "grass", Material::EARTH },   { "earth", Material::EARTH },    { "dirt", Material::EARTH },     { "ground", Material::EARTH },
            { "sand", Material::EARTH },    { "soil", Material::EARTH },     { "snow", Material::EARTH },     { "leaves", Material::EARTH },
            { "carpet", Material::CLOTH },  { "cloth", Material::CLOTH },    { "curtain", Material::CLOTH },  { "fabric", Material::CLOTH },
            { "wool", Material::CLOTH },    { "cushion", Material::CLOTH },  { "water", Material::WATER },    { "glass", Material::GLASS },
            { "window", Material::GLASS },  { "mirror", Material::GLASS },   { "metal", Material::METAL },    { "steel", Material::METAL },
            { "iron", Material::METAL },    { "copper", Material::METAL },   { "gold", Material::METAL },     { "wood", Material::WOOD },
            { "plank", Material::WOOD },    { "timber", Material::WOOD },    { "stone", Material::STONE },    { "brick", Material::STONE },
            { "rock", Material::STONE },    { "tile", Material::STONE },     { "concrete", Material::STONE }, { "marble", Material::STONE },
            { "cobble", Material::STONE },  { "roof", Material::STONE },     { "plaster", Material::PLASTER }, { "paint", Material::PLASTER },
            { "wall", Material::PLASTER },
        } };
        const auto isSame = [](char a, char b) { return std::tolower((unsigned char)a) == b; };
        const auto it = std::find_if(WORDS.begin(), WORDS.end(), [name, isSame](const Word& word)
                                     { return std::search(name.begin(), name.end(), word.part.begin(), word.part.end(), isSame) != name.end(); });
        CORE_ASSERT(fallback < Material::COUNT);
        return it != WORDS.end() ? it->material : fallback;
    }

    const char* getName(Material material)
    {
        const std::size_t place = (std::size_t)material;
        return NAMES[CORE_ASSERT(place < MATERIALS) ? place : 0];
    }

    Bands crossAir(float metres)
    {
        CORE_ASSERT(metres >= 0.0f);
        return { std::exp(-AIR_TAKES[0] * metres), std::exp(-AIR_TAKES[1] * metres), std::exp(-AIR_TAKES[2] * metres) };
    }
}
