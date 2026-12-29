#pragma once

#include <memory>
#include <span>
#include <string>
#include <vector>

#include "ComputeBuffer.h"
#include "Math.h"
#include "TextureHandle.h"

namespace engine
{
    // Colours a compute shader writes to, in a RWTexture2D<float4>. Anything can be drawn with it, as with a Texture.
    class ComputePicture
    {
    public:
        ComputePicture() = default;
        // What it holds is unknown until something is written to it. Vivid ones can be brighter than white and below black, for
        // shaders that keep amounts in them; the shader says [[vk::image_format("rgba16f")]] for those and "rgba8" for others.
        ComputePicture(int width, int height, bool isVivid = false);
        ~ComputePicture();
        ComputePicture(ComputePicture&& other) noexcept;
        ComputePicture& operator=(ComputePicture&& other) noexcept;

        [[nodiscard]] bool isLoaded() const { return mHandle.id != 0; }
        const TextureHandle& getHandle() const { return mHandle; }
        // As it is until this says otherwise
        void setSmooth(bool isSmooth);
        // Whether it comes round again past its edges, where it's drawn with. Otherwise those go on as they are.
        void setRepeating(bool isRepeating);

    private:
        TextureHandle mHandle{};
        bool mIsSmooth = true;
    };

    // A program for the graphics card that works things out for thousands of threads at once rather than drawing. Write it in
    // HLSL as name.comp.hlsl, which the build turns into what this takes. The README's "Compute shaders" shows one.
    class ComputeShader
    {
    public:
        // Not in browsers, nor on the oldest graphics cards and phones, so have something else for those
        [[nodiscard]] static bool isPossible();
        static constexpr const char* ENDING = ".comp.hlsl";

        ComputeShader();
        explicit ComputeShader(const char* pText);
        ~ComputeShader();
        ComputeShader(ComputeShader&& other) noexcept;
        ComputeShader& operator=(ComputeShader&& other) noexcept;

        // False when there was a mistake in it, which the log describes, or where there are none
        [[nodiscard]] bool isLoaded() const { return mpData != nullptr; }

        // By the names they have in the shader, until they're set again. Nothing happens when it has none by that name.
        void set(const char* pName, int value);
        void set(const char* pName, float value);
        void set(const char* pName, Vector2 value);
        void set(const char* pName, Vector3 value);
        void set(const char* pName, Vector4 value);
        void set(const char* pName, const Matrix& value);
        void set(const char* pName, std::span<const float> values);
        void set(const char* pName, std::span<const Vector4> values);
        // These have to outlive every run() that uses them
        void set(const char* pName, const ComputeBuffer& buffer);
        void set(const char* pName, const TextureHandle& texture); // To read from
        void set(const char* pName, const ComputePicture& picture); // To write to

        // With at least this many threads each way, rounded up to whole groups, so shaders check for those past the end. It
        // happens in turn with what's drawn and other shaders that are run. Best in onUpdate() or onRenderOffscreen(), as
        // phones and headsets are slowed down by one in the middle of drawing.
        void run(int x, int y = 1, int z = 1) const;

        // What it is to the graphics card, for the engine's own files
        struct Data;

    private:
        void send(const char* pName, const void* pValues, std::size_t itemSize, std::size_t count);
        void give(const char* pName, int kind, unsigned int id);

        std::unique_ptr<Data> mpData;
    };
}
