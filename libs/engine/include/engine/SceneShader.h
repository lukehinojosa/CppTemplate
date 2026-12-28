#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "ComputeShader.h"
#include "ShaderFile.h"

namespace engine
{
    // A compute shader of the game's own that makes something to see, for ComputedPoints or ComputedPicture. It's a file such as
    // assets/shaders/galaxy.comp.hlsl; see "Compute shaders" in the README.
    class SceneShader : public ShaderFile
    {
    public:
        enum class Kind
        {
            NONE,
            POINTS, // It includes points.hlsli,
            PICTURE // and this one canvas.hlsli
        };

        static constexpr const char* ENDING = ComputeShader::ENDING;
        [[nodiscard]] static bool isOne(std::string_view path) { return path.ends_with(ENDING); }
        static Kind findKind(std::string_view text);
        // What a line such as "// Suits: count 3000, glowing no" says of the component that uses it, by name
        using Suits = std::vector<std::pair<std::string, std::string>>;
        static Suits readSuits(std::string_view text);

        SceneShader() : ShaderFile(ENDING) {}

        Kind getKind() const { return mKind; }
        const Suits& getSuits() const { return mSuits; }
        // Loads it the first time, which needs a window. Null when it can't be used.
        ComputeShader* getShader();

    private:
        void onRead(const std::string& text) override;

        ComputeShader mShader;
        Suits mSuits;
        Kind mKind = Kind::NONE;
    };

    // What such a shader is told each time
    struct SceneStep
    {
        float seconds = 0.0f; // Since the last one
        std::optional<Vector3> other{}; // Where something it reacts to is, in the space of whatever shows it
        Vector2 otherPlace{}; // The same on a picture, from 0 to 1 from its top left,
        float otherAway = 0.0f; // and how far from that
    };
}
