#include "PipelineKey.h"

#include <cstring>

#include <core/Assert.h>

namespace renderer
{
    namespace
    {
        constexpr std::uint64_t HASH_START = 14695981039346656037u;
        constexpr std::uint64_t HASH_STEP = 1099511628211u;
    }

    PipelineKey describePipeline(const DrawState& state, const Geometry& geometry, Primitive primitive, const ShaderText& shader, const TargetKind& target)
    {
        PipelineKey key;
        for (const std::pair<std::string, int>& input : shader.inputs)
        {
            const std::size_t place = (std::size_t)input.second;
            if (!CORE_ASSERT(place < MAX_INPUTS))
            {
                continue;
            }
            const Input& given = geometry.inputs[place];
            const bool isConstant = given.element == Element::NONE;
            key.inputs[place] = { given.element, given.count, isConstant ? (std::uint16_t)0 : given.stride, given.isPerCopy && !isConstant ? 1u : 0u };
        }
        CORE_ASSERT(state.shader != 0);
        CORE_ASSERT(target.colorFormat != 0 || target.depthFormat != 0);
        key.shader = state.shader;
        key.target = target;
        key.primitive = (std::uint8_t)primitive;
        key.cull = (std::uint8_t)state.cull;
        key.isWireframe = state.isWireframe;
        key.testsDepth = state.testsDepth && target.depthFormat != 0;
        key.writesDepth = state.writesDepth && key.testsDepth != 0;
        key.isAlwaysInFront = state.isAlwaysInFront;
        key.isBlending = state.isBlending;
        key.writesAlpha = state.writesAlpha;
        if (state.isBlending)
        {
            const Blend& blend = state.blend;
            key.blend = { (std::uint8_t)blend.sourceColor, (std::uint8_t)blend.targetColor, (std::uint8_t)blend.sourceAlpha,
                          (std::uint8_t)blend.targetAlpha, (std::uint8_t)blend.color, (std::uint8_t)blend.alpha };
        }
        return key;
    }

    std::uint64_t hash(const PipelineKey& key)
    {
        std::array<std::uint32_t, sizeof(PipelineKey) / sizeof(std::uint32_t)> words{};
        static_assert(sizeof(words) == sizeof(PipelineKey));
        CORE_ASSERT(key.shader != 0);
        std::memcpy(words.data(), &key, sizeof(words));
        std::uint64_t result = HASH_START;
        for (const std::uint32_t word : words)
        {
            result = (result ^ word) * HASH_STEP;
        }
        return result;
    }

    bool isSame(const PipelineKey& a, const PipelineKey& b)
    {
        return std::memcmp(&a, &b, sizeof(a)) == 0;
    }
}
