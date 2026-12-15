#pragma once

#include <memory>
#include <span>

#include "Math.h"
#include "TextureHandle.h"

namespace engine
{
    // A program for the graphics card, freed with this object. Write it in HLSL, which the build turns into
    // what this takes, the same on desktop and the web. Load it after the window opens.
    class Shader
    {
    public:
        Shader(); // Draws like the plain one until a loaded one is moved in
        Shader(const char* pVertex, const char* pFragment);
        ~Shader();
        Shader(Shader&& other) noexcept;
        Shader& operator=(Shader&& other) noexcept;

        // False when there was a mistake in it, which the log describes
        [[nodiscard]] bool isLoaded() const { return mpData != nullptr; }

        // Finds the uniform by its name. Nothing happens when the shader has none by that name or doesn't use it.
        void set(const char* pName, int value);
        void set(const char* pName, float value);
        void set(const char* pName, Vector2 value);
        void set(const char* pName, Vector3 value);
        void set(const char* pName, Vector4 value);
        void set(const char* pName, const Matrix& value);
        void set(const char* pName, std::span<const float> values);
        void set(const char* pName, std::span<const Vector3> values);
        void set(const char* pName, std::span<const Vector4> values);
        // An extra texture for drawing after beginShader; a Material has room for its own
        void set(const char* pName, const TextureHandle& texture);

        // For the engine's own files
        struct Data;
        [[nodiscard]] Data* getData() const { return mpData.get(); }

    private:
        void send(const char* pName, const void* pValues, int kind, std::size_t count);

        std::unique_ptr<Data> mpData;
    };

    // The shapes in Draw2D.h and Draw3D.h use the shader between these. Meshes have a Material instead.
    void beginShader(const Shader& shader);
    void endShader();
}
