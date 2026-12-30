#include <algorithm>

#include <core/Assert.h>

#include "Device.h"
#include "Video.h"

namespace renderer
{
    namespace
    {
        constexpr std::uint32_t BLOCK = 16; // Video is made of squares this large
        constexpr std::uint32_t FOREVER = 0xffffffff;
        constexpr std::uint32_t QUALITY = 3; // Of the card's own levels. Those above it take far longer for next to nothing.
        constexpr std::uint32_t BUFFER_MS = 100; // The bits may be spent this unevenly, and whole pictures take more

        struct Level
        {
            StdVideoH264LevelIdc level;
            std::uint32_t blocks; // In a picture
            std::uint32_t blocksPerSecond;
        };

        // From the standard's table of how much whoever watches has to be able to take
        constexpr std::array<Level, 5> LEVELS = { { { STD_VIDEO_H264_LEVEL_IDC_3_1, 3600, 108000 },
                                                    { STD_VIDEO_H264_LEVEL_IDC_4_0, 8192, 245760 },
                                                    { STD_VIDEO_H264_LEVEL_IDC_4_2, 8704, 522240 },
                                                    { STD_VIDEO_H264_LEVEL_IDC_5_1, 36864, 983040 },
                                                    { STD_VIDEO_H264_LEVEL_IDC_5_2, 36864, 2073600 } } };

        StdVideoH264LevelIdc findLevel(const Video& video, StdVideoH264LevelIdc most)
        {
            const std::uint32_t blocks = video.size.width / BLOCK * (video.size.height / BLOCK);
            const std::uint32_t perSecond = blocks * (std::uint32_t)video.shape.rate;
            CORE_ASSERT(blocks > 0);
            CORE_ASSERT(perSecond > 0);
            const auto it = std::find_if(LEVELS.begin(), LEVELS.end(), [blocks, perSecond](const Level& level) { return blocks <= level.blocks && perSecond <= level.blocksPerSecond; });
            return std::min(it != LEVELS.end() ? it->level : LEVELS.back().level, most);
        }

        // Video is kept in parts of memory of its own that suit nothing else
        bool allocateFor(const VkMemoryRequirements& needs, VkDeviceMemory& memory)
        {
            const Device& gpu = device();
            CORE_ASSERT(needs.size > 0);
            CORE_ASSERT(memory == VK_NULL_HANDLE);
            for (const VkMemoryPropertyFlags wanted : { (VkMemoryPropertyFlags)VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, (VkMemoryPropertyFlags)0 })
            {
                for (std::uint32_t i = 0; i < gpu.memoryTypes.memoryTypeCount; i++)
                {
                    const bool fits = (needs.memoryTypeBits & 1u << i) != 0 && (gpu.memoryTypes.memoryTypes[i].propertyFlags & wanted) == wanted;
                    const VkMemoryAllocateInfo info{ VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, nullptr, needs.size, i };
                    if (fits && gpu.vk.allocateMemory(gpu.device, &info, nullptr, &memory) == VK_SUCCESS)
                    {
                        return true;
                    }
                }
            }
            warn("Out of memory for making video");
            return false;
        }

        bool giveMemory(Video& video)
        {
            const Device& gpu = device();
            std::uint32_t count = 0;
            CORE_ASSERT(video.session != VK_NULL_HANDLE);
            CORE_ASSERT(video.memory.empty());
            if (!worked(gpu.vk.getVideoSessionMemoryRequirementsKHR(gpu.device, video.session, &count, nullptr), "Couldn't ask what making video needs"))
            {
                return false;
            }
            std::vector<VkVideoSessionMemoryRequirementsKHR> needs(count, { VK_STRUCTURE_TYPE_VIDEO_SESSION_MEMORY_REQUIREMENTS_KHR, nullptr, 0, {} });
            if (!worked(gpu.vk.getVideoSessionMemoryRequirementsKHR(gpu.device, video.session, &count, needs.data()), "Couldn't ask what making video needs"))
            {
                return false;
            }
            std::vector<VkBindVideoSessionMemoryInfoKHR> parts(count);
            for (std::uint32_t i = 0; i < count; i++)
            {
                VkDeviceMemory memory = VK_NULL_HANDLE;
                if (!allocateFor(needs[i].memoryRequirements, memory))
                {
                    return false;
                }
                video.memory.push_back(memory);
                parts[i] = { VK_STRUCTURE_TYPE_BIND_VIDEO_SESSION_MEMORY_INFO_KHR, nullptr, needs[i].memoryBindIndex, memory, 0, needs[i].memoryRequirements.size };
            }
            return worked(gpu.vk.bindVideoSessionMemoryKHR(gpu.device, video.session, count, parts.data()), "Couldn't give video its memory");
        }

        bool makeSession(Video& video, const VideoKind& kind, const VideoLimits& limits)
        {
            const Device& gpu = device();
            VkVideoSessionCreateInfoKHR info{};
            info.sType = VK_STRUCTURE_TYPE_VIDEO_SESSION_CREATE_INFO_KHR;
            info.queueFamilyIndex = gpu.videoFamily;
            info.pVideoProfile = &kind.profile;
            info.pictureFormat = VIDEO_FORMAT;
            info.maxCodedExtent = video.size;
            info.referencePictureFormat = VIDEO_FORMAT;
            info.maxDpbSlots = Video::KEPT;
            info.maxActiveReferencePictures = 1;
            info.pStdHeaderVersion = &limits.all.stdHeaderVersion;
            CORE_ASSERT(gpu.hasVideo);
            CORE_ASSERT(video.session == VK_NULL_HANDLE);
            return worked(gpu.vk.createVideoSessionKHR(gpu.device, &info, nullptr, &video.session), "Couldn't start making video") && giveMemory(video);
        }

        // What it needs to say of the colours, and that each picture can be shown at once
        StdVideoH264SequenceParameterSetVui describeColors()
        {
            constexpr std::uint8_t BT709 = 1;
            StdVideoH264SequenceParameterSetVui about{};
            about.flags.video_signal_type_present_flag = 1;
            about.flags.color_description_present_flag = 1;
            about.flags.bitstream_restriction_flag = 1;
            about.video_format = 5; // Not said
            about.colour_primaries = BT709;
            about.transfer_characteristics = BT709;
            about.matrix_coefficients = BT709;
            about.max_num_reorder_frames = 0;
            about.max_dec_frame_buffering = 1;
            CORE_ASSERT(about.max_num_reorder_frames <= about.max_dec_frame_buffering);
            CORE_ASSERT(about.pHrdParameters == nullptr);
            return about;
        }

        StdVideoH264SequenceParameterSet describeVideo(const Video& video, StdVideoH264LevelIdc level)
        {
            StdVideoH264SequenceParameterSet about{};
            about.flags.direct_8x8_inference_flag = 1;
            about.flags.frame_mbs_only_flag = 1;
            about.flags.vui_parameters_present_flag = 1;
            about.profile_idc = STD_VIDEO_H264_PROFILE_IDC_HIGH;
            about.level_idc = level;
            about.chroma_format_idc = STD_VIDEO_H264_CHROMA_FORMAT_IDC_420;
            about.log2_max_frame_num_minus4 = 4;
            about.pic_order_cnt_type = STD_VIDEO_H264_POC_TYPE_0;
            about.log2_max_pic_order_cnt_lsb_minus4 = 4;
            about.max_num_ref_frames = 1;
            about.pic_width_in_mbs_minus1 = video.size.width / BLOCK - 1;
            about.pic_height_in_map_units_minus1 = video.size.height / BLOCK - 1;
            about.frame_crop_right_offset = (video.size.width - (std::uint32_t)video.shape.width) / 2;
            about.frame_crop_bottom_offset = (video.size.height - (std::uint32_t)video.shape.height) / 2;
            about.flags.frame_cropping_flag = about.frame_crop_right_offset + about.frame_crop_bottom_offset > 0 ? 1 : 0;
            CORE_ASSERT(about.frame_crop_right_offset < BLOCK);
            CORE_ASSERT(about.frame_crop_bottom_offset < BLOCK);
            return about;
        }

        // The bytes that come before a whole picture, as the card has settled them
        bool readHead(Video& video)
        {
            const Device& gpu = device();
            const VkVideoEncodeH264SessionParametersGetInfoKHR which{ VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_GET_INFO_KHR, nullptr, VK_TRUE, VK_TRUE, 0, 0 };
            const VkVideoEncodeSessionParametersGetInfoKHR info{ VK_STRUCTURE_TYPE_VIDEO_ENCODE_SESSION_PARAMETERS_GET_INFO_KHR, &which, video.parameters };
            std::size_t size = 0;
            CORE_ASSERT(video.parameters != VK_NULL_HANDLE);
            if (!worked(gpu.vk.getEncodedVideoSessionParametersKHR(gpu.device, &info, nullptr, &size, nullptr), "Couldn't read how a video begins"))
            {
                return false;
            }
            video.head.resize(size);
            CORE_ASSERT(size > 0);
            return worked(gpu.vk.getEncodedVideoSessionParametersKHR(gpu.device, &info, nullptr, &size, video.head.data()), "Couldn't read how a video begins");
        }

        bool makeParameters(Video& video, const VideoLimits& limits)
        {
            const Device& gpu = device();
            const StdVideoH264SequenceParameterSetVui colors = describeColors();
            StdVideoH264SequenceParameterSet all = describeVideo(video, findLevel(video, limits.h264.maxLevelIdc));
            all.pSequenceParameterSetVui = &colors;
            StdVideoH264PictureParameterSet each{};
            each.flags.transform_8x8_mode_flag = (limits.h264.stdSyntaxFlags & VK_VIDEO_ENCODE_H264_STD_TRANSFORM_8X8_MODE_FLAG_SET_BIT_KHR) != 0 ? 1 : 0;
            each.flags.entropy_coding_mode_flag = (limits.h264.stdSyntaxFlags & VK_VIDEO_ENCODE_H264_STD_ENTROPY_CODING_MODE_FLAG_SET_BIT_KHR) != 0 ? 1 : 0;
            each.flags.deblocking_filter_control_present_flag = 1;
            VkVideoEncodeH264SessionParametersAddInfoKHR sets{};
            sets.sType = VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_ADD_INFO_KHR;
            sets.stdSPSCount = 1;
            sets.pStdSPSs = &all;
            sets.stdPPSCount = 1;
            sets.pStdPPSs = &each;
            const VkVideoEncodeH264SessionParametersCreateInfoKHR h264{ VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_SESSION_PARAMETERS_CREATE_INFO_KHR, nullptr, 1, 1, &sets };
            const VkVideoEncodeQualityLevelInfoKHR quality{ VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUALITY_LEVEL_INFO_KHR, &h264, video.quality };
            const VkVideoSessionParametersCreateInfoKHR info{ VK_STRUCTURE_TYPE_VIDEO_SESSION_PARAMETERS_CREATE_INFO_KHR, &quality, 0, VK_NULL_HANDLE, video.session };
            CORE_ASSERT(video.session != VK_NULL_HANDLE);
            CORE_ASSERT(video.parameters == VK_NULL_HANDLE);
            return worked(gpu.vk.createVideoSessionParametersKHR(gpu.device, &info, nullptr, &video.parameters), "Couldn't describe a video") && readHead(video);
        }

        bool makeImage(const Video& video, const VideoKind& kind, VkImageUsageFlags usage, std::uint32_t layers, VkImage& image, Allocation& memory)
        {
            const Device& gpu = device();
            const std::array<std::uint32_t, 2> families = { gpu.queueFamily, gpu.videoFamily };
            VkImageCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
            info.pNext = &kind.list;
            info.imageType = VK_IMAGE_TYPE_2D;
            info.format = VIDEO_FORMAT;
            info.extent = { video.size.width, video.size.height, 1 };
            info.mipLevels = 1;
            info.arrayLayers = layers;
            info.samples = VK_SAMPLE_COUNT_1_BIT;
            info.tiling = VK_IMAGE_TILING_OPTIMAL;
            info.usage = usage;
            if ((usage & VK_IMAGE_USAGE_TRANSFER_DST_BIT) != 0) // It's filled while drawing
            {
                info.sharingMode = VK_SHARING_MODE_CONCURRENT;
                info.queueFamilyIndexCount = (std::uint32_t)families.size();
                info.pQueueFamilyIndices = families.data();
            }
            CORE_ASSERT(image == VK_NULL_HANDLE);
            CORE_ASSERT(layers > 0);
            if (!worked(gpu.vk.createImage(gpu.device, &info, nullptr, &image), "Couldn't make a picture for video"))
            {
                return false;
            }
            VkMemoryRequirements needs{};
            gpu.vk.getImageMemoryRequirements(gpu.device, image, &needs);
            return allocate(needs, MemoryUse::CARD, MemoryKind::PICTURE, memory) &&
                   worked(gpu.vk.bindImageMemory(gpu.device, image, getMemory(memory), memory.offset), "Couldn't give a picture for video its memory");
        }

        bool makeView(VkImage image, std::uint32_t layer, VkImageView& view)
        {
            const Device& gpu = device();
            VkImageViewCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            info.image = image;
            info.viewType = VK_IMAGE_VIEW_TYPE_2D;
            info.format = VIDEO_FORMAT;
            info.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, layer, 1 };
            CORE_ASSERT(image != VK_NULL_HANDLE);
            CORE_ASSERT(view == VK_NULL_HANDLE);
            return worked(gpu.vk.createImageView(gpu.device, &info, nullptr, &view), "Couldn't make a view of a picture for video");
        }

        // Where the card writes the video for us to read
        bool makeBits(const Video& video, const VideoKind& kind, VideoStep& step)
        {
            const Device& gpu = device();
            VkBufferCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
            info.pNext = &kind.list;
            info.size = video.bitsSize;
            info.usage = VK_BUFFER_USAGE_VIDEO_ENCODE_DST_BIT_KHR;
            CORE_ASSERT(video.bitsSize > 0);
            CORE_ASSERT(step.bits == VK_NULL_HANDLE);
            if (!worked(gpu.vk.createBuffer(gpu.device, &info, nullptr, &step.bits), "Couldn't make room for video"))
            {
                return false;
            }
            VkMemoryRequirements needs{};
            gpu.vk.getBufferMemoryRequirements(gpu.device, step.bits, &needs);
            return allocate(needs, MemoryUse::READING_BACK, MemoryKind::BUFFER, step.bitsMemory) &&
                   worked(gpu.vk.bindBufferMemory(gpu.device, step.bits, getMemory(step.bitsMemory), step.bitsMemory.offset), "Couldn't give video its room");
        }

        bool makeStep(const Video& video, const VideoKind& kind, VideoStep& step)
        {
            const Device& gpu = device();
            const VkFenceCreateInfo fence{ VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, nullptr, 0 };
            const VkSemaphoreCreateInfo semaphore{ VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, nullptr, 0 };
            const VkCommandBufferAllocateInfo commands{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, nullptr, video.pool, VK_COMMAND_BUFFER_LEVEL_PRIMARY, 1 };
            CORE_ASSERT(video.pool != VK_NULL_HANDLE);
            CORE_ASSERT(step.commands == VK_NULL_HANDLE);
            return makeImage(video, kind, VK_IMAGE_USAGE_VIDEO_ENCODE_SRC_BIT_KHR | VK_IMAGE_USAGE_TRANSFER_DST_BIT, 1, step.image, step.imageMemory) &&
                   makeView(step.image, 0, step.view) && makeBits(video, kind, step) &&
                   worked(gpu.vk.createFence(gpu.device, &fence, nullptr, &step.fence), "Couldn't make a fence") &&
                   worked(gpu.vk.createSemaphore(gpu.device, &semaphore, nullptr, &step.isDrawn), "Couldn't make a semaphore") &&
                   worked(gpu.vk.allocateCommandBuffers(gpu.device, &commands, &step.commands), "Couldn't make room for commands");
        }

        bool makePools(Video& video, const VideoKind& kind)
        {
            const Device& gpu = device();
            const VkCommandPoolCreateInfo pool{ VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, nullptr,
                                                VK_COMMAND_POOL_CREATE_TRANSIENT_BIT | VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, gpu.videoFamily };
            const VkQueryPoolVideoEncodeFeedbackCreateInfoKHR asked{ VK_STRUCTURE_TYPE_QUERY_POOL_VIDEO_ENCODE_FEEDBACK_CREATE_INFO_KHR, &kind.profile,
                                                                     VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_BUFFER_OFFSET_BIT_KHR | VK_VIDEO_ENCODE_FEEDBACK_BITSTREAM_BYTES_WRITTEN_BIT_KHR };
            const VkQueryPoolCreateInfo results{ VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO, &asked, 0, VK_QUERY_TYPE_VIDEO_ENCODE_FEEDBACK_KHR, (std::uint32_t)Video::STEPS, 0 };
            CORE_ASSERT(video.pool == VK_NULL_HANDLE);
            CORE_ASSERT(video.results == VK_NULL_HANDLE);
            return worked(gpu.vk.createCommandPool(gpu.device, &pool, nullptr, &video.pool), "Couldn't make room for commands") &&
                   worked(gpu.vk.createQueryPool(gpu.device, &results, nullptr, &video.results), "Couldn't make room for how video went");
        }
    }

    VideoKind::VideoKind()
    {
        h264 = { VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_PROFILE_INFO_KHR, nullptr, STD_VIDEO_H264_PROFILE_IDC_HIGH };
        use = { VK_STRUCTURE_TYPE_VIDEO_ENCODE_USAGE_INFO_KHR, &h264, VK_VIDEO_ENCODE_USAGE_STREAMING_BIT_KHR, VK_VIDEO_ENCODE_CONTENT_RENDERED_BIT_KHR,
                VK_VIDEO_ENCODE_TUNING_MODE_ULTRA_LOW_LATENCY_KHR };
        profile = { VK_STRUCTURE_TYPE_VIDEO_PROFILE_INFO_KHR, &use, VK_VIDEO_CODEC_OPERATION_ENCODE_H264_BIT_KHR, VK_VIDEO_CHROMA_SUBSAMPLING_420_BIT_KHR,
                    VK_VIDEO_COMPONENT_BIT_DEPTH_8_BIT_KHR, VK_VIDEO_COMPONENT_BIT_DEPTH_8_BIT_KHR };
        list = { VK_STRUCTURE_TYPE_VIDEO_PROFILE_LIST_INFO_KHR, nullptr, 1, &profile };
    }

    VideoBudget::VideoBudget(const VideoShape& shape, VkVideoEncodeRateControlModeFlagBitsKHR mode)
    {
        h264 = { VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_RATE_CONTROL_INFO_KHR, nullptr,
                 VK_VIDEO_ENCODE_H264_RATE_CONTROL_REGULAR_GOP_BIT_KHR | VK_VIDEO_ENCODE_H264_RATE_CONTROL_REFERENCE_PATTERN_FLAT_BIT_KHR, FOREVER, FOREVER, 0, 1 };
        const std::uint64_t bits = (std::uint64_t)shape.bitsPerSecond;
        h264Layer.sType = VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_RATE_CONTROL_LAYER_INFO_KHR; // Says nothing, but NVIDIA fails without it
        layer = { VK_STRUCTURE_TYPE_VIDEO_ENCODE_RATE_CONTROL_LAYER_INFO_KHR, &h264Layer, bits, bits, (std::uint32_t)shape.rate, 1 };
        all = { VK_STRUCTURE_TYPE_VIDEO_ENCODE_RATE_CONTROL_INFO_KHR, &h264, 0, mode, 1, &layer, BUFFER_MS, BUFFER_MS / 2 };
        CORE_ASSERT(shape.rate > 0);
        CORE_ASSERT(bits > 0);
    }

    bool readLimits(VideoLimits& limits)
    {
        const Device& gpu = device();
        const VideoKind kind;
        limits.h264.sType = VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_CAPABILITIES_KHR;
        limits.encoding.sType = VK_STRUCTURE_TYPE_VIDEO_ENCODE_CAPABILITIES_KHR;
        limits.encoding.pNext = &limits.h264;
        limits.all.sType = VK_STRUCTURE_TYPE_VIDEO_CAPABILITIES_KHR;
        limits.all.pNext = &limits.encoding;
        CORE_ASSERT(gpu.hasVideo);
        CORE_ASSERT(gpu.card != VK_NULL_HANDLE);
        return gpu.vk.getPhysicalDeviceVideoCapabilitiesKHR(gpu.card, &kind.profile, &limits.all) == VK_SUCCESS && limits.all.maxDpbSlots >= Video::KEPT &&
               limits.all.maxActiveReferencePictures >= 1;
    }

    bool startVideo(Video& video)
    {
        VideoLimits limits;
        const VideoKind kind;
        const VideoLayout layout = getVideoLayout(video.shape.width, video.shape.height);
        video.size = { (std::uint32_t)layout.rowBytes, (std::uint32_t)layout.rows };
        if (!readLimits(limits) || video.size.width > limits.all.maxCodedExtent.width || video.size.height > limits.all.maxCodedExtent.height ||
            video.size.width < limits.all.minCodedExtent.width || video.size.height < limits.all.minCodedExtent.height)
        {
            warn("The graphics card can't make video of this size");
            return false;
        }
        const VkVideoEncodeRateControlModeFlagsKHR modes = limits.encoding.rateControlModes;
        const bool isSteady = (modes & VK_VIDEO_ENCODE_RATE_CONTROL_MODE_CBR_BIT_KHR) != 0;
        video.budgetMode = isSteady ? VK_VIDEO_ENCODE_RATE_CONTROL_MODE_CBR_BIT_KHR : VK_VIDEO_ENCODE_RATE_CONTROL_MODE_VBR_BIT_KHR;
        if ((modes & video.budgetMode) == 0)
        {
            warn("The graphics card can't make video of a set size");
            return false;
        }
        video.quality = std::min(QUALITY, std::max(limits.encoding.maxQualityLevels, 1u) - 1);
        video.shape.bitsPerSecond = (int)std::min((std::uint64_t)video.shape.bitsPerSecond, limits.encoding.maxBitrate);
        const VkDeviceSize step = std::max(limits.all.minBitstreamBufferSizeAlignment, (VkDeviceSize)1);
        video.bitsSize = (layout.getSize() + step - 1) / step * step; // More than the picture as it is can't come of it
        CORE_ASSERT(video.bitsSize % step == 0);
        if (!makeSession(video, kind, limits) || !makeParameters(video, limits) || !makePools(video, kind) ||
            !makeImage(video, kind, VK_IMAGE_USAGE_VIDEO_ENCODE_DPB_BIT_KHR, Video::KEPT, video.kept, video.keptMemory))
        {
            return false;
        }
        bool isMade = true;
        for (std::uint32_t i = 0; i < Video::KEPT && isMade; i++)
        {
            isMade = makeView(video.kept, i, video.keptViews[i]);
        }
        for (std::size_t i = 0; i < Video::STEPS && isMade; i++)
        {
            isMade = makeStep(video, kind, video.steps[i]);
        }
        CORE_ASSERT(!isMade || !video.head.empty());
        return isMade;
    }

    void release(const Video& video)
    {
        const Device& gpu = device();
        CORE_ASSERT(gpu.device != VK_NULL_HANDLE);
        CORE_ASSERT(gpu.hasVideo);
        for (const VideoStep& step : video.steps) // Freeing none does nothing
        {
            gpu.vk.destroyImageView(gpu.device, step.view, nullptr);
            gpu.vk.destroyImage(gpu.device, step.image, nullptr);
            gpu.vk.destroyBuffer(gpu.device, step.bits, nullptr);
            gpu.vk.destroyFence(gpu.device, step.fence, nullptr);
            gpu.vk.destroySemaphore(gpu.device, step.isDrawn, nullptr);
            giveBack(step.imageMemory);
            giveBack(step.bitsMemory);
        }
        for (VkImageView view : video.keptViews)
        {
            gpu.vk.destroyImageView(gpu.device, view, nullptr);
        }
        gpu.vk.destroyImage(gpu.device, video.kept, nullptr);
        giveBack(video.keptMemory);
        gpu.vk.destroyQueryPool(gpu.device, video.results, nullptr);
        gpu.vk.destroyCommandPool(gpu.device, video.pool, nullptr);
        gpu.vk.destroyVideoSessionParametersKHR(gpu.device, video.parameters, nullptr);
        gpu.vk.destroyVideoSessionKHR(gpu.device, video.session, nullptr);
        for (VkDeviceMemory memory : video.memory)
        {
            gpu.vk.freeMemory(gpu.device, memory, nullptr);
        }
    }
}
