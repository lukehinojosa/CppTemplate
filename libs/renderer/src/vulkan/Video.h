#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include <vulkan/vulkan_core.h>

#include "Memory.h"
#include "renderer/Video.h"

// What Video.cpp and VideoStart.cpp share
namespace renderer
{
    // Which kind of video it is, said again with everything that has to do with it
    struct VideoKind
    {
        VideoKind();
        VideoKind(const VideoKind&) = delete;
        VideoKind& operator=(const VideoKind&) = delete;

        VkVideoEncodeH264ProfileInfoKHR h264{};
        VkVideoEncodeUsageInfoKHR use{};
        VkVideoProfileInfoKHR profile{};
        VkVideoProfileListInfoKHR list{};
    };

    // How many bits it may take
    struct VideoBudget
    {
        VideoBudget(const VideoShape& shape, VkVideoEncodeRateControlModeFlagBitsKHR mode);
        VideoBudget(const VideoBudget&) = delete;
        VideoBudget& operator=(const VideoBudget&) = delete;

        VkVideoEncodeH264RateControlInfoKHR h264{};
        VkVideoEncodeH264RateControlLayerInfoKHR h264Layer{};
        VkVideoEncodeRateControlLayerInfoKHR layer{};
        VkVideoEncodeRateControlInfoKHR all{};
    };

    // One picture on its way through
    struct VideoStep
    {
        VkImage image = VK_NULL_HANDLE;
        VkImageView view = VK_NULL_HANDLE;
        Allocation imageMemory;
        VkBuffer bits = VK_NULL_HANDLE; // What comes out
        Allocation bitsMemory;
        VkCommandBuffer commands = VK_NULL_HANDLE;
        VkFence fence = VK_NULL_HANDLE;
        VkSemaphore isDrawn = VK_NULL_HANDLE;
        bool isWhole = false;
        bool isSent = false; // Or it went wrong
    };

    struct Video
    {
        static constexpr std::size_t STEPS = 4;
        static constexpr std::uint32_t KEPT = 2; // The last picture as whoever watches has it, and the one being made

        VideoShape shape;
        VkExtent2D size{}; // In whole blocks
        std::uint32_t quality = 0; // The card's own levels
        VkVideoEncodeRateControlModeFlagBitsKHR budgetMode = VK_VIDEO_ENCODE_RATE_CONTROL_MODE_DEFAULT_KHR;
        VkVideoSessionKHR session = VK_NULL_HANDLE;
        std::vector<VkDeviceMemory> memory;
        VkVideoSessionParametersKHR parameters = VK_NULL_HANDLE;
        std::vector<std::uint8_t> head; // Ahead of every whole picture
        VkImage kept = VK_NULL_HANDLE;
        Allocation keptMemory;
        std::array<VkImageView, KEPT> keptViews{};
        VkCommandPool pool = VK_NULL_HANDLE;
        VkQueryPool results = VK_NULL_HANDLE;
        VkDeviceSize bitsSize = 0;
        std::array<VideoStep, STEPS> steps;
        std::uint64_t added = 0;
        std::uint64_t taken = 0;
        std::uint32_t sinceWhole = 0; // Pictures
        std::uint16_t wholeCount = 0;
        std::uint32_t lastKept = 0; // Where in kept the last one is
        bool isStarted = false;
    };

    // What the card says it can do
    struct VideoLimits
    {
        VkVideoEncodeH264CapabilitiesKHR h264{};
        VkVideoEncodeCapabilitiesKHR encoding{};
        VkVideoCapabilitiesKHR all{};
    };

    inline constexpr VkFormat VIDEO_FORMAT = VK_FORMAT_G8_B8R8_2PLANE_420_UNORM;

    // VideoStart.cpp. Leaves what it made there when it goes wrong, for release().
    [[nodiscard]] bool readLimits(VideoLimits& limits);
    [[nodiscard]] bool startVideo(Video& video);
    // Once the card is done with it
    void release(const Video& video);
}
