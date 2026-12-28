#pragma once

#include <string>
#include <string_view>

#include "Shader.h"
#include "ShaderFile.h"

namespace engine
{
    // A shader of the game's own that changes the finished 3D picture, for ScreenLook::shaders. It's a file such as
    // assets/shaders/waves.frag.hlsl; see "Shaders for a camera" in the README.
    class ScreenShader : public ShaderFile
    {
    public:
        static constexpr const char* ENDING = ".frag.hlsl";
        [[nodiscard]] static bool isOne(std::string_view path) { return path.ends_with(ENDING); }
        // For isMoving(), out of a shader's text
        [[nodiscard]] static bool usesTime(std::string_view text);

        ScreenShader() : ShaderFile(ENDING) {}

        // Whether it goes by the time, so that it changes a picture that's standing still
        [[nodiscard]] bool isMoving() const { return mIsMoving; }
        // Loads it the first time, which needs a window. Null when it can't be used.
        Shader* getShader();

    private:
        void onRead(const std::string& text) override;

        Shader mShader;
        bool mIsMoving = false;
    };
}
