#pragma once

#include <array>
#include <cstdint>
#include <deque>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include <vulkan/vulkan_core.h>

#include "../PipelineKey.h"
#include "../ShaderText.h"
#include "../Warn.h"
#include "Functions.h"
#include "Memory.h"
#include "Video.h"
#include "renderer/Graphics.h"
#include "renderer/Rays.h"

// What the files of this folder share. There is one window and one graphics card, so there is one of these.
//
// Draws to a target are collected until something else is drawn to or needs its picture, so a pass knows from the start
// what has to be kept. That matters most on phones and headsets, whose chips draw a picture a tile at a time.
namespace renderer
{
    inline constexpr float FURTHEST = 1.0f; // Of depths
    inline constexpr std::uint32_t EYES = 2;
    inline constexpr std::size_t HALVES = 2; // Of a shader

    struct Texture
    {
        VkImage image = VK_NULL_HANDLE;
        VkImageView whole = VK_NULL_HANDLE; // For shaders
        VkImageView drawn = VK_NULL_HANDLE; // For drawing into, which is only the full size
        Allocation memory;
        TextureShape shape;
        VkFormat format = VK_FORMAT_UNDEFINED;
        std::uint32_t pictures = 1; // One for each eye, or just one
        VkImageLayout rest = VK_IMAGE_LAYOUT_UNDEFINED; // How it's laid out whenever nothing is being done with it
        Sampling sampling;
        VkSampler sampler = VK_NULL_HANDLE;
        VkSampler finer = VK_NULL_HANDLE; // The same with DrawState::shift's offset, once that's been asked for
        float finerBy = 0.0f;
        std::uint64_t lastUse = 0; // The batch of commands it was last part of
        std::uint64_t lastDrawn = 0; // The one it was last drawn into by
        bool isBlank = true;
        bool isPassing = false; // Never kept once a pass is over, so it may have no memory
        bool isBorrowed = false; // The headset's
        VkImageView density = VK_NULL_HANDLE; // How finely the headset wants each part of it drawn
        bool usesDensity = false;
        unsigned int smoothColors = 0; // Goes along with an eye's depth: what's drawn, before its edges are smoothed
        unsigned int keptDepth = 0; // The same, with what's in it for shaders once a pass that keeps it is over
    };

    struct Buffer
    {
        VkBuffer buffer = VK_NULL_HANDLE;
        Allocation memory;
        std::size_t size = 0;
        std::uint64_t lastUse = 0;
        std::uint64_t lastUpdate = 0;
        bool isShared = false; // Compute shaders can write to it, so what's put in it waits its turn among the draws
    };

    struct Target
    {
        unsigned int color = 0;
        unsigned int depth = 0;
        unsigned int resolved = 0; // Its colours with one sample each, kept up to date by every pass
        // Left for the next pass to do, as passes are slow on phones
        bool clearsColor = false;
        bool clearsDepth = false;
        bool forgetsDepth = false;
        bool keepsDepth = false; // For shaders to read, where it would never leave the card's chip
        bool isForEyes = false; // Both of a headset's, which owns what's smoothed
        bool startsAtTop = false; // Drawn the right way up, as headsets want it
        Color clearColor{};
    };

    struct Shader : ShaderText
    {
        std::array<VkShaderModule, HALVES> halves{};
        VkShaderModule rays = VK_NULL_HANDLE; // In place of the fragment half, for following rays
        bool drawsBothEyes = false;
        // Where its values were last written, and in which batch
        std::uint64_t batch = 0;
        std::uint64_t eyesVersion = 0;
        std::array<VkDescriptorSet, HALVES> sets{};
        std::array<std::uint32_t, HALVES> offsets{};
        std::uint32_t eyesOffset = 0;
    };

    struct ComputeWay : ShaderText
    {
        VkShaderModule code = VK_NULL_HANDLE;
        std::array<VkDescriptorSetLayout, 2> layouts{}; // What it reads, and what it writes
        VkPipelineLayout layout = VK_NULL_HANDLE;
        VkPipeline pipeline = VK_NULL_HANDLE;
    };

    struct ComputeShader
    {
        ComputeWay plain;
        ComputeWay rays; // In its place for following rays, if it has one that does
    };

    // Memory that's written by us and read by the card, reused once the card is done with it
    struct Chunk
    {
        unsigned int buffer = 0;
        VkBuffer handle = VK_NULL_HANDLE;
        unsigned char* pData = nullptr;
        std::size_t size = 0;
        std::size_t used = 0;
        VkDescriptorPool pool = VK_NULL_HANDLE;
        std::array<VkDescriptorSet, HALVES> sets{}; // For shaders to read their values from it
    };

    struct TextureSet
    {
        std::array<VkDescriptorImageInfo, MAX_TEXTURES> textures{};
        std::size_t count = 0;
        VkDescriptorSet set = VK_NULL_HANDLE;
    };

    // Freed, but the card may still need it
    struct Garbage
    {
        std::vector<VkBuffer> buffers;
        std::vector<VkImage> images;
        std::vector<VkImageView> views;
        std::vector<VkFramebuffer> framebuffers;
        std::vector<VkPipeline> pipelines;
        std::vector<VkShaderModule> shaders;
        std::vector<VkPipelineLayout> pipelineLayouts;
        std::vector<VkDescriptorSetLayout> setLayouts;
        std::vector<VkQueryPool> queries;
        std::vector<VkAccelerationStructureKHR> structures;
        std::vector<Allocation> memory;
    };

    struct Screen;

    // Commands that are sent to the card together
    struct Batch
    {
        std::uint64_t number = 0;
        VkFence fence = VK_NULL_HANDLE;
        VkCommandPool pool = VK_NULL_HANDLE;
        VkCommandBuffer copies = VK_NULL_HANDLE; // Everything written for this batch, ahead of the draws that need it
        VkCommandBuffer draws = VK_NULL_HANDLE;
        VkCommandBuffer screen = VK_NULL_HANDLE; // What has to wait until the screen has a picture free
        VkSemaphore acquired = VK_NULL_HANDLE;
        bool hasCopies = false;
        bool hasDraws = false;
        Screen* pScreen = nullptr; // Which it draws on, if any
        bool isFrame = false; // The last of one
        std::vector<Chunk> chunks;
        std::vector<VkDescriptorPool> pools;
        std::vector<TextureSet> textureSets;
        std::vector<VkDescriptorPool> scenePools;
        std::size_t scenes = 0; // Given out from those
        std::vector<VkDescriptorPool> computePools;
        std::size_t computes = 0;
        std::vector<VkSemaphore> watchers; // Told once it's done
        Garbage garbage;
    };

    enum class Start : std::uint8_t
    {
        KEEP,
        CLEAR,
        IGNORE
    };

    enum class End : std::uint8_t
    {
        KEEP,
        FORGET
    };

    // What kind of pass it is. Pipelines go with any that only differ in how they start and end.
    struct PassKind
    {
        TargetKind target;
        Start colorStart = Start::IGNORE;
        End colorEnd = End::FORGET;
        Start depthStart = Start::IGNORE;
        End depthEnd = End::FORGET;
        // How its pictures are laid out before and after
        VkImageLayout colorRest = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        VkImageLayout depthRest = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        VkImageLayout resolvedRest = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        bool keepsDepth = false; // With one sample each, in a picture of its own
    };

    struct Pass
    {
        PassKind kind;
        VkRenderPass pass = VK_NULL_HANDLE;
    };

    // Every picture a pass draws into, with nulls for what there's none of
    struct PassPictures
    {
        VkImageView color = VK_NULL_HANDLE;
        VkImageView depth = VK_NULL_HANDLE;
        VkImageView resolved = VK_NULL_HANDLE;
        VkImageView density = VK_NULL_HANDLE;
        VkImageView keptDepth = VK_NULL_HANDLE;
        std::uint32_t width = 0;
        std::uint32_t height = 0;

        bool operator==(const PassPictures&) const = default;
    };

    struct Framebuffer
    {
        PassPictures pictures;
        VkFramebuffer framebuffer = VK_NULL_HANDLE;
    };

    struct Pipeline
    {
        PipelineKey key;
        VkPipeline pipeline = VK_NULL_HANDLE;
    };

    // Everything one draw needs, so that it can be done later
    struct Call
    {
        PipelineKey key;
        Region viewport; // Counted from the bottom, as is the scissor
        Region scissor;
        float shiftX = 0.0f;
        float shiftY = 0.0f;
        std::array<VkBuffer, MAX_INPUTS> buffers{};
        std::array<VkDeviceSize, MAX_INPUTS> offsets{};
        std::uint32_t bufferCount = 0;
        VkBuffer indices = VK_NULL_HANDLE;
        VkBuffer counts = VK_NULL_HANDLE; // See Draw::counts
        std::array<VkDescriptorSet, HALVES> values{};
        std::array<std::uint32_t, HALVES> valueOffsets{};
        std::uint32_t eyesOffset = 0;
        VkDescriptorSet textures = VK_NULL_HANDLE;
        VkDescriptorSet scene = VK_NULL_HANDLE; // Only when it follows rays
        VkQueryPool times = VK_NULL_HANDLE; // When there's one, this only notes the time there, as one part of a timer turns into the next
        std::uint32_t firstTime = 0;
        Draw what;
    };

    // The pictures a window shows
    struct Screen
    {
        SDL_Window* pWindow = nullptr;
        VkSurfaceKHR surface = VK_NULL_HANDLE;
        void* pSystemWindow = nullptr; // Android's, which it can replace at any time
        VkSwapchainKHR swapchain = VK_NULL_HANDLE;
        VkFormat format = VK_FORMAT_UNDEFINED;
        VkExtent2D size{};
        std::vector<VkImage> images;
        std::vector<VkImageView> views;
        std::vector<VkSemaphore> rendered;
        std::uint32_t current = 0;
        bool isStale = true; // It has to be made again
        bool isLost = false; // So does the surface
    };

    // Counts only while the card has something of ours to do, not while it waits for a headset or a screen
    struct Timer
    {
        static constexpr std::uint32_t MOST_STRETCHES = 128;

        VkQueryPool queries = VK_NULL_HANDLE;
        std::uint32_t stretches = 0; // One for each batch it ran over, and each time it was split
        std::array<std::uint8_t, MOST_STRETCHES> partOf{};
        std::uint8_t part = 0;
        bool isInStretch = false;
        bool hasScreenStretch = false;
        std::uint64_t batch = 0; // The one it ended in
    };

    // Triangles, or a whole scene of them, sorted so that rays quickly find what they meet
    struct RayStructure
    {
        VkAccelerationStructureKHR structure = VK_NULL_HANDLE;
        Buffer memory;
    };

    struct RayShape
    {
        RayStructure sorted;
        VkDeviceAddress address = 0;
        Geometry geometry;
        Draw what;
        bool isMoving = false;
    };

    // Where the card puts a texture for us to read
    struct Reader
    {
        Buffer buffer;
        std::uint64_t batch = 0; // Which it's written by, or 0 for none
    };

    struct RayScene
    {
        std::vector<RaySolid> solids;
        std::vector<unsigned int> textures; // In the order shaders count them
        RayStructure sorted;
        std::size_t room = 0; // For this many solids
        std::uint64_t sortedBatch = 0; // Which it was last sorted in
        std::uint64_t batch = 0; // Which the set is for
        VkDescriptorSet set = VK_NULL_HANDLE;
        std::array<unsigned int, MOST_RAY_BUFFERS> buffers{};
        bool isNew = false;
    };

    // Where each eye sees what's drawn for both, as shaders read it
    using EyeMoves = std::array<std::array<float, 16>, EYES>;

    struct Device
    {
        Functions vk;
        VkInstance instance = VK_NULL_HANDLE;
        VkDebugUtilsMessengerEXT messenger = VK_NULL_HANDLE;
        VkPhysicalDevice card = VK_NULL_HANDLE;
        VkDevice device = VK_NULL_HANDLE;
        VkQueue queue = VK_NULL_HANDLE;
        std::uint32_t queueFamily = 0;
        VkPhysicalDeviceProperties properties{};
        VkPhysicalDeviceMemoryProperties memoryTypes{};
        std::vector<std::string> extensions; // The instance's and the device's that are in use
        bool canDrawBothEyes = false;
        bool hasDensity = false;
        bool canKeepDepth = false; // Of what both eyes see, smoothed or not
        bool canTime = false;
        bool hasSmallNumbers = false; // Newer cards have ones of 8 bits, which NVIDIA made its latest upscaling for
        bool hasRays = false;
        bool wantsVideo = false; // Set before the card is connected to
        bool hasVideo = false;
        std::uint32_t videoFamily = 0;
        VkQueue videoQueue = VK_NULL_HANDLE;
        bool isWindowChecked = false; // That its target is still the window's size
        bool isWindowResized = false; // This frame, which raylib may not know yet
        bool isBatchOpen = false;
        bool hasDrawnEyes = false; // This frame
        std::vector<MemoryBlock> memory;

        SDL_Window* pWindow = nullptr;
        int samples = 1;
        ScreenSync sync = ScreenSync::IGNORE;
        Screen screen;
        std::unordered_map<SDL_Window*, Screen> otherScreens; // Of the windows beside the main one

        std::unordered_map<unsigned int, Texture> textures;
        std::unordered_map<unsigned int, Buffer> buffers;
        std::unordered_map<unsigned int, Target> targets;
        std::unordered_map<unsigned int, Shader> shaders;
        std::unordered_map<unsigned int, ComputeShader> computeShaders;
        std::unordered_map<unsigned int, Timer> timers;
        std::unordered_map<unsigned int, Reader> readers;
        std::unordered_map<unsigned int, Video> videos;
        std::unordered_map<unsigned int, RayShape> rayShapes;
        RayScene rayScene;
        Buffer rayScratch; // Where the card works things out while sorting
        unsigned int lastId = 0;

        Batch current;
        std::uint64_t batch = 1; // The number of the one being written, or the next
        std::uint64_t finished = 0; // The last one the card is done with
        std::deque<Batch> sent;
        std::vector<Batch> spareBatches;
        std::vector<Chunk> spareChunks;

        DrawState state;
        unsigned int target = WINDOW;
        unsigned int windowStandIn = WINDOW; // See setWindowStandIn()
        std::array<unsigned int, MAX_TEXTURES> boundTextures{};
        std::array<Color, MAX_INPUTS> constantInputs{};
        std::vector<Call> calls; // To the target in use

        EyeMoves eyeMoves{};
        std::uint64_t eyesVersion = 1;

        unsigned int runningTimer = 0;
        unsigned int endingTimer = 0; // Left until the frame's last draw

        std::array<VkDescriptorSetLayout, 4> setLayouts{};
        VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
        VkPipelineCache pipelineCache = VK_NULL_HANDLE;
        std::unordered_multimap<std::uint64_t, Pipeline> pipelines;
        std::vector<Pass> passes;
        std::vector<Framebuffer> framebuffers;
        std::vector<std::pair<Sampling, VkSampler>> samplers;
        std::array<unsigned int, 3> fallbacks{}; // For textures that aren't bound, by TextureKind
    };
    [[nodiscard]] Device& device();

    [[nodiscard]] unsigned int nextId();
    [[nodiscard]] Texture* findTexture(unsigned int id);
    // None when all of it is to be drawn as finely
    [[nodiscard]] VkImageView getDensity(const Texture& texture);
    [[nodiscard]] Buffer* findBuffer(unsigned int id);
    [[nodiscard]] Target* findTarget(unsigned int id);
    [[nodiscard]] Shader* findShader(unsigned int id);
    // Logs it when it didn't
    [[nodiscard]] bool worked(VkResult result, const char* pWhat);

    // Start.cpp: finds a card and connects to it
    [[nodiscard]] bool startVulkan();
    void stopVulkan();

    // Commands.cpp
    [[nodiscard]] bool openBatch();
    // Null when the card has stopped working
    [[nodiscard]] VkCommandBuffer copies();
    [[nodiscard]] VkCommandBuffer draws();
    enum class Wait
    {
        NO,
        FOR_CARD
    };
    // Sends off the commands so far
    void submit(Wait wait);
    void waitForFrames(std::size_t most);
    // What's put here is freed once the card is done with it
    [[nodiscard]] Garbage& getGarbage();
    void freeBatches();

    // Memory to write to for this batch
    struct Room
    {
        VkBuffer buffer = VK_NULL_HANDLE;
        unsigned int id = 0;
        std::size_t offset = 0;
        unsigned char* pData = nullptr;
        std::array<VkDescriptorSet, HALVES> sets{};
    };
    [[nodiscard]] bool findRoom(std::size_t size, std::size_t alignment, Room& room);

    // Textures.cpp
    [[nodiscard]] VkFormat toVulkan(Format format);
    [[nodiscard]] VkSampleCountFlagBits toSampleCount(int samples);
    [[nodiscard]] int fitSamples(int samples); // To what the card can do
    [[nodiscard]] unsigned int addTexture(Texture& texture); // Makes its picture too. Gives 0 when it can't.
    [[nodiscard]] bool makeViews(Texture& texture);
    [[nodiscard]] VkSampler findSampler(const Sampling& sampling);
    void release(const Texture& texture);
    // From one layout to another, after whatever came before and ahead of whatever comes next
    void moveLayout(VkCommandBuffer commands, const Texture& texture, VkImageLayout from, VkImageLayout to);

    // Buffers.cpp
    [[nodiscard]] bool makeHandle(Buffer& buffer, MemoryUse use, VkBufferUsageFlags more = 0);
    void release(const Buffer& buffer);

    // Shaders.cpp
    [[nodiscard]] bool makeModule(const std::vector<unsigned char>& code, VkShaderModule& made);

    // Compute.cpp: has the card finish what's been drawn, copied and computed before anything that comes next
    void waitForAll(VkCommandBuffer commands);

    // Rays.cpp
    [[nodiscard]] bool makeSceneLayout(VkDescriptorSetLayout& layout);
    // The scene as shaders in this batch are given it, or null when there's none
    [[nodiscard]] VkDescriptorSet findRayScene();
    void freeRays();

    // Passes.cpp
    [[nodiscard]] VkRenderPass findPass(const PassKind& kind);
    [[nodiscard]] VkFramebuffer findFramebuffer(const PassPictures& pictures, VkRenderPass pass);
    void dropFramebuffers(VkImageView view);

    // Targets.cpp
    void endPass();
    void fitWindowTarget();
    [[nodiscard]] TargetKind describeTarget(const Target& target);
    // Draws the window straight to the screen, with no copy. False when only part of the picture is waiting to be drawn.
    [[nodiscard]] bool drawToScreen(VkCommandBuffer commands);
    // A texture with the target's colours, one sample each. 0 when there is none.
    [[nodiscard]] unsigned int resolve(unsigned int target);

    // Pipelines.cpp
    [[nodiscard]] bool makeLayouts();
    [[nodiscard]] VkPipeline findPipeline(const PipelineKey& key);
    void freePipelines(unsigned int shader);

    // Draw.cpp: does the draws that have waited, in the pass that's open
    void drawCalls(VkCommandBuffer commands, const TargetKind& target, int height);

    // Screen.cpp
    [[nodiscard]] bool makeSurface(Screen& screen, SDL_Window* pWindow);
    void closeScreen(Screen& screen);

    // Timers.cpp
    // Around what a batch draws, while a timer runs
    void beginTimedPart(VkCommandBuffer commands);
    void endTimedPart(VkCommandBuffer commands);
    // Where a timer was split among the draws that waited
    void noteTimes(VkCommandBuffer commands, const Call& call);
    // Around what's drawn straight onto the screen, once it's there to draw on
    void beginTimedScreen(VkCommandBuffer commands);
    // At the end of the frame. Without a screen to show it on, there are no commands for one.
    void finishTimer(VkCommandBuffer screen);
}
