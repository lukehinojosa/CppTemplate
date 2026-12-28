#pragma once

#include <array>
#include <cstdint>
#include <deque>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <SDL3/SDL_gpu.h>

#include "../PipelineKey.h"
#include "../ShaderText.h"
#include "../Warn.h"
#include "renderer/Graphics.h"

// What the files of this library share. There is one window and one graphics card, so there is one of these.
namespace renderer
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
        bool isShared = false; // Compute shaders can write to it
    };

    struct ComputeShader : ShaderText
    {
        SDL_GPUComputePipeline* pPipeline = nullptr;
    };

    // Where the card puts part of a buffer for us to read
    struct Reader
    {
        SDL_GPUTransferBuffer* pTransfer = nullptr;
        std::size_t size = 0;
        std::uint64_t batch = 0; // Which it's written by, or 0 for none
    };

    struct Target
    {
        unsigned int color = 0;
        unsigned int depth = 0;
        unsigned int resolved = 0; // Its colours with one sample each, kept up to date by every pass
        // Left for the next pass to do, as passes are slow on phones
        bool clearsColor = false;
        bool clearsDepth = false;
        Color clearColor{};
    };

    struct Shader : ShaderText
    {
        std::array<SDL_GPUShader*, 2> halves{};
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

    struct Pipeline
    {
        PipelineKey key;
        SDL_GPUGraphicsPipeline* pPipeline = nullptr;
    };

    // Everything one draw needs, so that it can be done later
    struct Call
    {
        PipelineKey key;
        SDL_GPUViewport viewport{};
        SDL_Rect scissor{};
        std::array<SDL_GPUTextureSamplerBinding, MAX_TEXTURES> textures{};
        std::array<SDL_GPUBufferBinding, MAX_INPUTS> buffers{};
        SDL_GPUBufferBinding indices{};
        SDL_GPUBuffer* pCounts = nullptr; // See renderer::Draw::counts
        Uint32 textureCount = 0;
        Uint32 bufferCount = 0;
        // The shader's values in Device::values, when they've changed since the draw before
        std::size_t firstValue = 0;
        std::array<std::size_t, 2> valueCounts{};
        Draw what;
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
        std::unordered_map<unsigned int, ComputeShader> computeShaders;
        std::unordered_map<unsigned int, Reader> readers;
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
        unsigned int windowStandIn = WINDOW; // See setWindowStandIn()
        std::array<unsigned int, MAX_TEXTURES> boundTextures{};
        std::array<Color, MAX_INPUTS> constantInputs{};
        unsigned int pushedShader = 0; // Whose values the commands have
        SDL_GPUGraphicsPipeline* pPipelineInUse = nullptr;

        // Draws to the window wait here until it's known whether they make up the whole picture
        bool isWindowDrawnLate = false;
        std::vector<Call> calls;
        std::vector<unsigned char> values;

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

    // The current target's. Null when it can't be drawn to.
    [[nodiscard]] SDL_GPURenderPass* pass();
    void fitWindowTarget();
    // Draws the window straight to the screen, with no copy. False when only part of the picture is waiting to be drawn.
    [[nodiscard]] bool drawToScreen(SDL_GPUTexture* pScreen, int width, int height);
    // A texture with the target's colours, one sample each. 0 when there is none.
    [[nodiscard]] unsigned int resolve(unsigned int target);

    // Memory to write to, in a place that's copied from before anything in this batch is drawn
    [[nodiscard]] Chunk* findRoom(std::vector<Chunk>& chunks, std::vector<Chunk>& spares, std::size_t size, std::size_t alignment);
    void release(const Buffer& buffer);
    void release(const Texture& texture);

    [[nodiscard]] SDL_GPUTextureFormat toSdl(Format format);
    [[nodiscard]] SDL_GPUSampleCount toSampleCount(int samples);
    [[nodiscard]] TargetKind describeTarget();
    [[nodiscard]] SDL_GPUGraphicsPipeline* findPipeline(const PipelineKey& key);
    // Does the draws that have waited, in the pass that's open. A height is for the screen itself, which is the other way up.
    void drawCalls(int screenHeight = 0);
    void freePipelines(unsigned int shader);
}
