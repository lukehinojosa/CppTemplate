#pragma once

#include <string>

#include <engine/ComputedPicture.h>
#include <engine/ComputedPoints.h>
#include <engine/SceneShader.h>

#include "Component.h"
#include "Reference.h"
#include "ShaderValues.h"

namespace engine
{
    struct Material;
}

namespace objects
{
    class GameObject;

    // Has the graphics card work out something to see with a shader of the game's own: up to hundreds of thousands of points
    // round its object, or a picture on the Shape beside it. What the shader can be told is listed here by the names it has there.
    class ComputeShader : public Component
    {
    public:
        static constexpr const char* TYPE = "ComputeShader";
        static constexpr const char* HELP = "Moves thousands of points, or paints the Shape beside it, with a shader";

        std::string file; // Such as assets/shaders/galaxy.comp.hlsl
        int count = 20000; // Of points
        std::string picture = "glow"; // What each looks like, as engine::ParticleSettings::picture
        bool isGlowing = true; // It shines by itself. Otherwise points cover what's behind them, and a picture is lit as its Shape is.
        int width = 256; // Pixels of a painted picture
        int height = 256;
        bool isSmooth = true; // Its pixels run into each other from close by
        Reference<GameObject> reactsTo; // Whose place the shader is told, for those that go by it

        void visit(Properties& values) override;
        void connect(Events& events) override;
        void onChanged() override;
        void onStart() override;
        void onUpdate(float dt) override;
        void onDrawSoon(const Showing& showing) override;
        void onDrawLast(const Drawing& drawing) override;

        // Goes on for a while, which it does by itself while the game plays
        void advance(float dt);
        // Takes the count, the size and so on that its file says suit it, such as when it has just been given one
        void suit();
        // From the start
        void restart();
        // Has a Shape show the picture, if there's one yet
        void dress(engine::Material& material) const;

        engine::SceneShader::Kind getKind() const { return mShader.getKind(); }
        // Changes one of the shader's own values, such as for a script. Nothing happens when it has none by that name.
        void set(const std::string& name, engine::Vector4 value);
        // The number, or the first of them. 0 when it has none by that name.
        float getNumber(const std::string& name);
        // Why there's nothing to see, or nothing
        std::string getProblem() const;

    private:
        // Where the other thing is, for the shader
        engine::SceneStep findStep(float dt) const;

        engine::SceneShader mShader;
        ShaderValues mValues;
        engine::ComputedPoints mPoints;
        engine::ComputedPicture mPicture;
    };
}
