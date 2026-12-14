#pragma once

#include <array>
#include <cstdint>
#include <deque>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <SDL3/SDL_gpu.h>

#include "sdl_graphics/Graphics.h"

// What the files of this library share. There is one window and one graphics card, so there is one of these.
namespace sdl_graphics
{
    inline constexpr float FURTHEST = 1.0f; // Of depths

    struct Texture
    {
        SDL_GPUTexture* pTexture = nullptr;
        TextureShape shape;
        Sampling sampling;
        SDL_GPUSampler* pSampler = nullptr;
        std::uint64_t lastUse = 0; // The batch of commands it was last part of
        bool isBlank = true;
    };

    struct Buffer
    {
        SDL_GPUBuffer* pBuffer = nullptr;
        std::size_t size = 0;
        std::uint64_t lastUse = 0;
    };

    struct Target
    {
        unsigned int color = 0;
        unsigned int depth = 0;
        unsigned int resolved = 0; // Its colours with one sample each, made when first needed
    };

    enum class TextureKind
    {
        PLAIN,
        COMPARED,
        CUBE
    };

    // One of a shader's values, which both of its halves can have
    struct Uniform
    {
        struct Place
        {
            bool isUsed = false;
            std::size_t offset = 0;
            std::size_t itemSize = 0;
            std::size_t count = 0;
            std::size_t stride = 0;
        };
        std::string name;
        std::array<Place, 2> places; // In the vertex half and the fragment half
        int texture = -1;
    };

    struct ShaderHalf
    {
        SDL_GPUShader* pShader = nullptr;
        std::vector<unsigned char> values;
    };

    struct Shader
    {
        std::array<ShaderHalf, 2> halves;
        std::vector<Uniform> uniforms;
        std::vector<std::pair<std::string, int>> inputs;
        std::vector<TextureKind> textureKinds;
        std::array<std::size_t, MAX_TEXTURES> textures{}; // The place each one reads from
        bool hasChanged = true;
    };

    // Memory that's written by us and read by the card, reused once the card is done with it
    struct Chunk
    {
        SDL_GPUTransferBuffer* pTransfer = nullptr;
        unsigned int buffer = 0; // Copied to here at the end, when it's for streaming
        unsigned char* pData = nullptr;
        std::size_t size = 0;
        std::size_t used = 0;
    };

    struct BufferCopy
    {
        SDL_GPUTransferBufferLocation from;
        SDL_GPUBufferRegion to;
    };

    struct TextureCopy
    {
        SDL_GPUTextureTransferInfo from;
        SDL_GPUTextureRegion to;
    };

    struct Submission
    {
        SDL_GPUFence* pFence = nullptr;
        std::vector<Chunk> chunks;
    };

    // Everything that makes the card need another pipeline. Compared as bytes, so nothing in it may be left unset.
    struct PipelineKey
    {
        struct KeyInput
        {
            std::uint32_t format;
            std::uint16_t stride;
            std::uint16_t isPerCopy;
        };
        std::array<KeyInput, MAX_INPUTS> inputs;
        std::uint32_t shader;
        std::uint32_t colorFormat;
        std::uint32_t depthFormat;
        std::uint8_t samples;
        std::uint8_t primitive;
        std::uint8_t cull;
        std::uint8_t isWireframe;
        std::uint8_t testsDepth;
        std::uint8_t writesDepth;
        std::uint8_t isBlending;
        std::uint8_t isAlwaysInFront;
        std::array<std::uint8_t, 8> blend;
    };
    static_assert(sizeof(PipelineKey) == MAX_INPUTS * 8 + 12 + 8 + 8);

    struct Pipeline
    {
        PipelineKey key;
        SDL_GPUGraphicsPipeline* pPipeline = nullptr;
    };

    struct Device
    {
        SDL_GPUDevice* pDevice = nullptr;
        SDL_Window* pWindow = nullptr;
        int samples = 1;
        ScreenSync sync = ScreenSync::IGNORE;

        std::unordered_map<unsigned int, Texture> textures;
        std::unordered_map<unsigned int, Buffer> buffers;
        std::unordered_map<unsigned int, Target> targets;
        std::unordered_map<unsigned int, Shader> shaders;
        unsigned int lastId = 0;

        // The commands being written, and the pass they're in, if any
        SDL_GPUCommandBuffer* pCommands = nullptr;
        SDL_GPURenderPass* pPass = nullptr;
        std::uint64_t batch = 1;
        bool isWindowChecked = false; // That its target is still the window's size
        bool isWindowResized = false; // This frame, which raylib may not know yet

        std::vector<Chunk> streams;
        std::vector<Chunk> uploads;
        std::vector<Chunk> spareStreams;
        std::vector<Chunk> spareUploads;
        std::vector<BufferCopy> bufferCopies;
        std::vector<TextureCopy> textureCopies;
        std::deque<Submission> submissions;
        // Freed, but still needed by the commands being written
        std::vector<SDL_GPUBuffer*> oldBuffers;
        std::vector<SDL_GPUTexture*> oldTextures;

        DrawState state;
        unsigned int target = WINDOW;
        std::array<unsigned int, MAX_TEXTURES> boundTextures{};
        std::array<Color, MAX_INPUTS> constantInputs;
        unsigned int pushedShader = 0; // Whose values the commands have
        SDL_GPUGraphicsPipeline* pPipelineInUse = nullptr;

        std::unordered_multimap<std::uint64_t, Pipeline> pipelines;
        std::vector<std::pair<Sampling, SDL_GPUSampler*>> samplers;
        std::array<unsigned int, 3> fallbacks{}; // For textures that aren't bound, by TextureKind
    };
    [[nodiscard]] Device& device();

    [[nodiscard]] unsigned int nextId();
    [[nodiscard]] Texture* findTexture(unsigned int id);
    [[nodiscard]] Buffer* findBuffer(unsigned int id);
    [[nodiscard]] Target* findTarget(unsigned int id);
    [[nodiscard]] Shader* findShader(unsigned int id);
    void warn(const char* pWhat);

    // Starts a batch of commands if none is being written. Null when the card has stopped working.
    [[nodiscard]] SDL_GPUCommandBuffer* commands();
    void endPass();
    // Sends off the commands so far
    enum class Wait
    {
        NO,
        FOR_CARD
    };
    void submit(Wait wait);

    enum class Contents
    {
        KEEP,
        CLEAR
    };
    // Null when the target can't be drawn to
    [[nodiscard]] SDL_GPURenderPass* beginPass(Contents contents, const Color& color);
    [[nodiscard]] SDL_GPURenderPass* pass();
    // A texture with the target's colours, one sample each. 0 when there is none.
    [[nodiscard]] unsigned int resolve(unsigned int target);

    // Memory to write to, in a place that's copied from before anything in this batch is drawn
    [[nodiscard]] Chunk* findRoom(std::vector<Chunk>& chunks, std::vector<Chunk>& spares, std::size_t size, std::size_t alignment);
    void release(const Buffer& buffer);
    void release(const Texture& texture);

    [[nodiscard]] SDL_GPUTextureFormat toSdl(Format format);
    [[nodiscard]] SDL_GPUSampleCount toSampleCount(int samples);
    [[nodiscard]] SDL_GPUGraphicsPipeline* findPipeline(const Geometry& geometry, Primitive primitive);
    void freePipelines(unsigned int shader);
}
