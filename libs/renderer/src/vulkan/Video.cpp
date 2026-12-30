#include "Video.h"

#include <algorithm>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::uint64_t LONGEST_WAIT = 2000000000; // In nanoseconds

        Video* findVideo(unsigned int id)
        {
            std::unordered_map<unsigned int, Video>& videos = device().videos;
            const auto it = videos.find(id);
            return it == videos.end() ? nullptr : &it->second;
        }

        void moveAll(VkCommandBuffer commands, VkImage image, VkImageLayout from, VkImageLayout to, std::uint32_t layers)
        {
            VkImageMemoryBarrier barrier{};
            barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
            barrier.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
            barrier.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
            barrier.oldLayout = from;
            barrier.newLayout = to;
            barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.image = image;
            barrier.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, layers };
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            CORE_ASSERT(image != VK_NULL_HANDLE);
            device().vk.cmdPipelineBarrier(commands, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 0, nullptr, 0, nullptr, 1, &barrier);
        }

        // From the shared buffer into the picture the video part of the card reads
        void copyIn(VkCommandBuffer commands, const Video& video, const Buffer& from, VkImage to)
        {
            const Device& gpu = device();
            const VkDeviceSize brightness = (VkDeviceSize)video.size.width * video.size.height;
            std::array<VkBufferImageCopy, 2> planes{};
            planes[0].imageSubresource = { VK_IMAGE_ASPECT_PLANE_0_BIT, 0, 0, 1 };
            planes[0].imageExtent = { video.size.width, video.size.height, 1 };
            planes[1].bufferOffset = brightness;
            planes[1].imageSubresource = { VK_IMAGE_ASPECT_PLANE_1_BIT, 0, 0, 1 };
            planes[1].imageExtent = { video.size.width / 2, video.size.height / 2, 1 };
            CORE_ASSERT(from.buffer != VK_NULL_HANDLE);
            CORE_ASSERT(from.size >= brightness * 3 / 2);
            waitForAll(commands);
            moveAll(commands, to, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1);
            gpu.vk.cmdCopyBufferToImage(commands, from.buffer, to, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, (std::uint32_t)planes.size(), planes.data());
            moveAll(commands, to, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_VIDEO_ENCODE_SRC_KHR, 1);
        }

        // One of the pictures that are kept, as the standard and as Vulkan describe it
        struct Kept
        {
            Kept(const Video& video, std::uint32_t place, std::uint32_t number)
            {
                const bool isWhole = number == 0;
                CORE_ASSERT(place < Video::KEPT);
                CORE_ASSERT(video.keptViews[place] != VK_NULL_HANDLE);
                about.primary_pic_type = isWhole ? STD_VIDEO_H264_PICTURE_TYPE_IDR : STD_VIDEO_H264_PICTURE_TYPE_P;
                about.FrameNum = number % NUMBERS;
                about.PicOrderCnt = (std::int32_t)(number * 2);
                h264 = { VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_DPB_SLOT_INFO_KHR, nullptr, &about };
                picture = { VK_STRUCTURE_TYPE_VIDEO_PICTURE_RESOURCE_INFO_KHR, nullptr, { 0, 0 }, video.size, 0, video.keptViews[place] };
                slot = { VK_STRUCTURE_TYPE_VIDEO_REFERENCE_SLOT_INFO_KHR, &h264, (std::int32_t)place, &picture };
            }
            Kept(const Kept&) = delete;
            Kept& operator=(const Kept&) = delete;

            static constexpr std::uint32_t NUMBERS = 256; // They start over after this many

            StdVideoEncodeH264ReferenceInfo about{};
            VkVideoEncodeH264DpbSlotInfoKHR h264{};
            VkVideoPictureResourceInfoKHR picture{};
            VkVideoReferenceSlotInfoKHR slot{};
        };

        void encode(const Video& video, const VideoStep& step, const Kept& last, const Kept& next)
        {
            const Device& gpu = device();
            const bool isWhole = step.isWhole;
            StdVideoEncodeH264SliceHeader slice{};
            slice.slice_type = isWhole ? STD_VIDEO_H264_SLICE_TYPE_I : STD_VIDEO_H264_SLICE_TYPE_P;
            const VkVideoEncodeH264NaluSliceInfoKHR slices{ VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_NALU_SLICE_INFO_KHR, nullptr, 0, &slice };
            StdVideoEncodeH264ReferenceListsInfo lists{};
            std::fill(std::begin(lists.RefPicList0), std::end(lists.RefPicList0), (std::uint8_t)STD_VIDEO_H264_NO_REFERENCE_PICTURE);
            std::fill(std::begin(lists.RefPicList1), std::end(lists.RefPicList1), (std::uint8_t)STD_VIDEO_H264_NO_REFERENCE_PICTURE);
            lists.RefPicList0[0] = isWhole ? (std::uint8_t)STD_VIDEO_H264_NO_REFERENCE_PICTURE : (std::uint8_t)last.slot.slotIndex;
            StdVideoEncodeH264PictureInfo about{};
            about.flags.IdrPicFlag = isWhole ? 1 : 0;
            about.flags.is_reference = 1;
            about.idr_pic_id = video.wholeCount;
            about.primary_pic_type = next.about.primary_pic_type;
            about.frame_num = next.about.FrameNum;
            about.PicOrderCnt = next.about.PicOrderCnt;
            about.pRefLists = &lists;
            const VkVideoEncodeH264PictureInfoKHR h264{ VK_STRUCTURE_TYPE_VIDEO_ENCODE_H264_PICTURE_INFO_KHR, nullptr, 1, &slices, &about, VK_FALSE };
            VkVideoEncodeInfoKHR info{};
            info.sType = VK_STRUCTURE_TYPE_VIDEO_ENCODE_INFO_KHR;
            info.pNext = &h264;
            info.dstBuffer = step.bits;
            info.dstBufferRange = video.bitsSize;
            info.srcPictureResource = { VK_STRUCTURE_TYPE_VIDEO_PICTURE_RESOURCE_INFO_KHR, nullptr, { 0, 0 }, video.size, 0, step.view };
            info.pSetupReferenceSlot = &next.slot;
            info.referenceSlotCount = isWhole ? 0 : 1;
            info.pReferenceSlots = isWhole ? nullptr : &last.slot;
            const std::uint32_t result = (std::uint32_t)(&step - video.steps.data());
            CORE_ASSERT(result < Video::STEPS);
            CORE_ASSERT(last.slot.slotIndex != next.slot.slotIndex);
            gpu.vk.cmdBeginQuery(step.commands, video.results, result, 0);
            gpu.vk.cmdEncodeVideoKHR(step.commands, &info);
            gpu.vk.cmdEndQuery(step.commands, video.results, result);
        }

        void settle(const Video& video, VkCommandBuffer commands, const VideoBudget& budget)
        {
            const VkVideoEncodeQualityLevelInfoKHR quality{ VK_STRUCTURE_TYPE_VIDEO_ENCODE_QUALITY_LEVEL_INFO_KHR, &budget.all, video.quality };
            const VkVideoCodingControlInfoKHR info{ VK_STRUCTURE_TYPE_VIDEO_CODING_CONTROL_INFO_KHR, &quality,
                                                    VK_VIDEO_CODING_CONTROL_RESET_BIT_KHR | VK_VIDEO_CODING_CONTROL_ENCODE_RATE_CONTROL_BIT_KHR |
                                                        VK_VIDEO_CODING_CONTROL_ENCODE_QUALITY_LEVEL_BIT_KHR };
            CORE_ASSERT(!video.isStarted);
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            device().vk.cmdControlVideoCodingKHR(commands, &info);
        }

        bool record(const Video& video, const VideoStep& step)
        {
            const Device& gpu = device();
            const VideoBudget budget(video.shape, video.budgetMode);
            const Kept last(video, video.lastKept, video.sinceWhole - (step.isWhole ? 0 : 1));
            const Kept next(video, (video.lastKept + 1) % Video::KEPT, video.sinceWhole);
            const VkCommandBufferBeginInfo begin{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, nullptr, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT, nullptr };
            CORE_ASSERT(step.isWhole == (video.sinceWhole == 0));
            CORE_ASSERT(video.isStarted || step.isWhole);
            if (!worked(gpu.vk.beginCommandBuffer(step.commands, &begin), "Couldn't begin a list of commands"))
            {
                return false;
            }
            const VkImageLayout before = video.isStarted ? VK_IMAGE_LAYOUT_VIDEO_ENCODE_DPB_KHR : VK_IMAGE_LAYOUT_UNDEFINED;
            moveAll(step.commands, video.kept, before, VK_IMAGE_LAYOUT_VIDEO_ENCODE_DPB_KHR, Video::KEPT);
            gpu.vk.cmdResetQueryPool(step.commands, video.results, (std::uint32_t)(&step - video.steps.data()), 1);
            std::array<VkVideoReferenceSlotInfoKHR, 2> slots = { next.slot, last.slot };
            slots[0].slotIndex = -1; // It isn't there until this is done
            VkVideoBeginCodingInfoKHR info{};
            info.sType = VK_STRUCTURE_TYPE_VIDEO_BEGIN_CODING_INFO_KHR;
            info.pNext = video.isStarted ? &budget.all : nullptr;
            info.videoSession = video.session;
            info.videoSessionParameters = video.parameters;
            info.referenceSlotCount = step.isWhole ? 1 : 2;
            info.pReferenceSlots = slots.data();
            const VkVideoEndCodingInfoKHR end{ VK_STRUCTURE_TYPE_VIDEO_END_CODING_INFO_KHR, nullptr, 0 };
            const VkMemoryBarrier read{ VK_STRUCTURE_TYPE_MEMORY_BARRIER, nullptr, VK_ACCESS_MEMORY_WRITE_BIT, VK_ACCESS_HOST_READ_BIT };
            gpu.vk.cmdBeginVideoCodingKHR(step.commands, &info);
            if (!video.isStarted)
            {
                settle(video, step.commands, budget);
            }
            encode(video, step, last, next);
            gpu.vk.cmdEndVideoCodingKHR(step.commands, &end);
            gpu.vk.cmdPipelineBarrier(step.commands, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_HOST_BIT, 0, 1, &read, 0, nullptr, 0, nullptr);
            return worked(gpu.vk.endCommandBuffer(step.commands), "Couldn't end a list of commands");
        }

        bool send(const VideoStep& step)
        {
            const Device& gpu = device();
            const VkPipelineStageFlags stage = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
            VkSubmitInfo info{};
            info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            info.waitSemaphoreCount = 1;
            info.pWaitSemaphores = &step.isDrawn;
            info.pWaitDstStageMask = &stage;
            info.commandBufferCount = 1;
            info.pCommandBuffers = &step.commands;
            CORE_ASSERT(gpu.videoQueue != VK_NULL_HANDLE);
            CORE_ASSERT(step.fence != VK_NULL_HANDLE);
            return worked(gpu.vk.resetFences(gpu.device, 1, &step.fence), "Couldn't reuse a fence") &&
                   worked(gpu.vk.queueSubmit(gpu.videoQueue, 1, &info, step.fence), "The graphics card didn't take the commands for video");
        }

        // What the card says of a picture it has made
        struct Result
        {
            std::uint32_t offset = 0;
            std::uint32_t size = 0;
            std::int32_t status = 0;
        };

        void readStep(const Video& video, std::uint32_t which, VideoPiece& piece)
        {
            const Device& gpu = device();
            const VideoStep& step = video.steps[which];
            Result result;
            const VkResult read = gpu.vk.getQueryPoolResults(gpu.device, video.results, which, 1, sizeof(result), &result, sizeof(result), VK_QUERY_RESULT_WITH_STATUS_BIT_KHR);
            const bool isMade = worked(read, "Couldn't ask how video went") && result.status == VK_QUERY_RESULT_STATUS_COMPLETE_KHR;
            if (!isMade || !CORE_ASSERT((VkDeviceSize)result.offset + result.size <= video.bitsSize) || !CORE_ASSERT(step.bitsMemory.pData != nullptr))
            {
                return;
            }
            if (step.isWhole)
            {
                piece.bytes = video.head;
            }
            const unsigned char* pStart = step.bitsMemory.pData + result.offset;
            piece.bytes.insert(piece.bytes.end(), pStart, pStart + result.size);
        }
    }

    void setVideoWanted(bool isWanted)
    {
        CORE_ASSERT(!isOpen());
        device().wantsVideo = isWanted;
    }

    bool hasVideo()
    {
        return device().hasVideo;
    }

    unsigned int makeVideo(const VideoShape& shape)
    {
        Device& gpu = device();
        if (!gpu.hasVideo || !CORE_ASSERT(shape.width > 0 && shape.height > 0) || !CORE_ASSERT(shape.rate > 0 && shape.bitsPerSecond > 0))
        {
            return 0;
        }
        Video video;
        video.shape = shape;
        if (!startVideo(video))
        {
            release(video);
            return 0;
        }
        const unsigned int id = nextId();
        gpu.videos[id] = std::move(video);
        CORE_ASSERT(findVideo(id) != nullptr);
        return id;
    }

    void freeVideo(unsigned int id)
    {
        const Device& gpu = device();
        const Video* pVideo = findVideo(id);
        if (pVideo == nullptr)
        {
            return;
        }
        submit(Wait::FOR_CARD); // Which copies into its pictures
        for (const VideoStep& step : pVideo->steps)
        {
            if (step.isSent)
            {
                (void)worked(gpu.vk.waitForFences(gpu.device, 1, &step.fence, VK_TRUE, LONGEST_WAIT), "Couldn't wait for video"); // It's let go of either way
            }
        }
        release(*pVideo);
        device().videos.erase(id);
        CORE_ASSERT(findVideo(id) == nullptr);
    }

    bool addPicture(unsigned int id, unsigned int buffer, bool isWhole)
    {
        Device& gpu = device();
        Video* pVideo = findVideo(id);
        const Buffer* pBuffer = findBuffer(buffer);
        if (pVideo == nullptr || !CORE_ASSERT(pBuffer != nullptr && pBuffer->isShared) || pVideo->added - pVideo->taken >= Video::STEPS)
        {
            return false;
        }
        endPass();
        VkCommandBuffer commands = draws();
        if (commands == VK_NULL_HANDLE)
        {
            return false;
        }
        Video& video = *pVideo;
        VideoStep& step = video.steps[video.added % Video::STEPS];
        step.isWhole = isWhole || !video.isStarted;
        video.sinceWhole = step.isWhole ? 0 : video.sinceWhole + 1;
        copyIn(commands, video, *pBuffer, step.image);
        findBuffer(buffer)->lastUse = gpu.batch;
        gpu.current.watchers.push_back(step.isDrawn);
        submit(Wait::NO); // So that it's begun while the rest of the frame is still drawn
        step.isSent = record(video, step) && send(step);
        video.isStarted = video.isStarted || step.isSent;
        video.lastKept = (video.lastKept + 1) % Video::KEPT;
        video.wholeCount = (std::uint16_t)(video.wholeCount + (step.isWhole ? 1 : 0));
        video.added++;
        CORE_ASSERT(video.added > video.taken);
        return true;
    }

    bool takePiece(unsigned int id, VideoPiece& piece)
    {
        const Device& gpu = device();
        Video* pVideo = findVideo(id);
        if (pVideo == nullptr || pVideo->taken == pVideo->added)
        {
            return false;
        }
        const std::uint32_t which = (std::uint32_t)(pVideo->taken % Video::STEPS);
        VideoStep& step = pVideo->steps[which];
        if (step.isSent && gpu.vk.waitForFences(gpu.device, 1, &step.fence, VK_TRUE, 0) == VK_TIMEOUT)
        {
            return false;
        }
        piece.bytes.clear();
        piece.isWhole = step.isWhole;
        if (step.isSent)
        {
            readStep(*pVideo, which, piece);
        }
        step.isSent = false;
        pVideo->taken++;
        CORE_ASSERT(pVideo->taken <= pVideo->added);
        return true;
    }
}
