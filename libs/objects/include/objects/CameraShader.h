#pragma once

#include <memory>
#include <string>
#include <vector>

#include <engine/ScreenShader.h>

#include "Component.h"

namespace objects
{
    // Changes the picture of the Camera beside it with a shader of the game's own, over all the camera's effects. With several,
    // each changes what the one above it made. What the shader can be told is listed here by the names it has there.
    class CameraShader : public Component
    {
    public:
        static constexpr const char* TYPE = "CameraShader";
        static constexpr const char* HELP = "Changes the whole picture of the camera beside it with a shader";

        std::string file; // Such as assets/shaders/waves.frag.hlsl

        void visit(Properties& values) override;

        // Changes one of the shader's own values, such as for a script. Nothing happens when it has none by that name.
        void set(const std::string& name, engine::Vector4 value);
        // The number, or the first of them. 0 when it has none by that name.
        float getNumber(const std::string& name);

        // With its values in it, for engine::ScreenLook::shaders
        engine::ScreenShader& prepare();
        [[nodiscard]] bool isMoving() const { return mShader.isMoving(); }
        // Why it isn't seen, or nothing
        const std::string& getProblem() const { return mShader.getProblem(); }

    private:
        using Settings = engine::ScreenShader::Settings;

        // Reads the file when it's another one, or has been edited. Values keep going by their names.
        void follow();
        Property describe(const std::shared_ptr<const Settings>& settings, std::size_t which);

        engine::ScreenShader mShader;
        std::vector<engine::Vector4> mValues; // One for each of its settings
    };
}
