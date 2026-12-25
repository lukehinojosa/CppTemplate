#include <algorithm>

#include <SDL3/SDL_video.h>
#include <SDL3/SDL_vulkan.h>

#include <core/Assert.h>
#include <core/Platform.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        // With two, Android games run at half the screen's rate
        constexpr std::size_t MOST_FRAMES_QUEUED = core::IS_ANDROID ? 3 : 2;
        constexpr std::uint32_t PICTURES = 3;
        constexpr std::uint64_t LONGEST_WAIT = 1000000000; // In nanoseconds
        constexpr std::uint32_t CHOOSES_OWN_SIZE = 0xFFFFFFFF; // What Vulkan says for a window that's as large as its picture

        // Android takes a game's window away while it's in the background, and gives it another one after
        void* findSystemWindow(SDL_Window* pWindow)
        {
            CORE_ASSERT(pWindow != nullptr);
            return SDL_GetPointerProperty(SDL_GetWindowProperties(pWindow), SDL_PROP_WINDOW_ANDROID_WINDOW_POINTER, nullptr);
        }

        void freePictures(Screen& screen)
        {
            Device& gpu = device();
            CORE_ASSERT(gpu.sent.empty());
            for (VkImageView view : screen.views)
            {
                dropFramebuffers(view);
                getGarbage().views.push_back(view);
            }
            for (VkSemaphore semaphore : screen.rendered)
            {
                gpu.vk.destroySemaphore(gpu.device, semaphore, nullptr);
            }
            screen.views.clear();
            screen.rendered.clear();
            screen.images.clear();
        }

        VkSurfaceFormatKHR chooseFormat(const Screen& screen)
        {
            const Device& gpu = device();
            std::uint32_t count = 0;
            VkSurfaceFormatKHR chosen{};
            if (!worked(gpu.vk.getPhysicalDeviceSurfaceFormatsKHR(gpu.card, screen.surface, &count, nullptr), "Couldn't ask what the screen can show") || count == 0)
            {
                return chosen;
            }
            std::vector<VkSurfaceFormatKHR> formats(count);
            if (!worked(gpu.vk.getPhysicalDeviceSurfaceFormatsKHR(gpu.card, screen.surface, &count, formats.data()), "Couldn't ask what the screen can show"))
            {
                return chosen;
            }
            CORE_ASSERT(count > 0);
            chosen = formats[0];
            // The first of these is what the window's own picture has, so it can be drawn straight to the screen
            for (VkFormat wanted : { VK_FORMAT_B8G8R8A8_UNORM, VK_FORMAT_R8G8B8A8_UNORM })
            {
                const auto it = std::find_if(formats.begin(), formats.end(), [wanted](const VkSurfaceFormatKHR& format)
                {
                    return format.format == wanted && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
                });
                chosen = it != formats.end() ? *it : chosen;
            }
            CORE_ASSERT(chosen.format != VK_FORMAT_UNDEFINED);
            return chosen;
        }

        VkPresentModeKHR chooseMode(const Screen& screen)
        {
            const Device& gpu = device();
            const bool isWaiting = gpu.sync == ScreenSync::WAIT && &screen == &gpu.screen; // Once a frame is enough
            std::uint32_t count = 0;
            VkPresentModeKHR chosen = VK_PRESENT_MODE_FIFO_KHR; // Which is always there
            if (isWaiting || gpu.vk.getPhysicalDeviceSurfacePresentModesKHR(gpu.card, screen.surface, &count, nullptr) != VK_SUCCESS)
            {
                return chosen;
            }
            std::vector<VkPresentModeKHR> modes(count);
            if (!worked(gpu.vk.getPhysicalDeviceSurfacePresentModesKHR(gpu.card, screen.surface, &count, modes.data()), "Couldn't ask how the screen can wait"))
            {
                return chosen;
            }
            CORE_ASSERT(count > 0);
            for (VkPresentModeKHR wanted : { VK_PRESENT_MODE_MAILBOX_KHR, VK_PRESENT_MODE_IMMEDIATE_KHR })
            {
                chosen = std::find(modes.begin(), modes.end(), wanted) != modes.end() ? wanted : chosen;
            }
            return chosen;
        }

        VkExtent2D chooseSize(const Screen& screen, const VkSurfaceCapabilitiesKHR& can)
        {
            int width = 0;
            int height = 0;
            // Android counts its size before the screen is turned
            const bool isOurs = core::IS_ANDROID || can.currentExtent.width == CHOOSES_OWN_SIZE;
            if (!isOurs || !SDL_GetWindowSizeInPixels(screen.pWindow, &width, &height) || width <= 0 || height <= 0)
            {
                return isOurs ? VkExtent2D{} : can.currentExtent;
            }
            CORE_ASSERT(can.maxImageExtent.width > 0);
            CORE_ASSERT(can.maxImageExtent.height > 0);
            return { std::clamp((std::uint32_t)width, can.minImageExtent.width, can.maxImageExtent.width),
                     std::clamp((std::uint32_t)height, can.minImageExtent.height, can.maxImageExtent.height) };
        }

        bool makePictures(Screen& screen)
        {
            const Device& gpu = device();
            std::uint32_t count = 0;
            CORE_ASSERT(screen.images.empty());
            if (!worked(gpu.vk.getSwapchainImagesKHR(gpu.device, screen.swapchain, &count, nullptr), "Couldn't get the screen's pictures"))
            {
                return false;
            }
            screen.images.resize(count);
            if (!worked(gpu.vk.getSwapchainImagesKHR(gpu.device, screen.swapchain, &count, screen.images.data()), "Couldn't get the screen's pictures"))
            {
                return false;
            }
            for (VkImage image : screen.images)
            {
                VkImageViewCreateInfo info{};
                info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
                info.image = image;
                info.viewType = VK_IMAGE_VIEW_TYPE_2D;
                info.format = screen.format;
                info.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
                const VkSemaphoreCreateInfo semaphoreInfo{ VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, nullptr, 0 };
                VkImageView view = VK_NULL_HANDLE;
                VkSemaphore semaphore = VK_NULL_HANDLE;
                if (!worked(gpu.vk.createImageView(gpu.device, &info, nullptr, &view), "Couldn't make a view of the screen") ||
                    !worked(gpu.vk.createSemaphore(gpu.device, &semaphoreInfo, nullptr, &semaphore), "Couldn't make a semaphore"))
                {
                    return false;
                }
                screen.views.push_back(view);
                screen.rendered.push_back(semaphore);
            }
            CORE_ASSERT(screen.views.size() == screen.images.size());
            return true;
        }

        VkSwapchainCreateInfoKHR describeSwapchain(const Screen& screen, const VkSurfaceCapabilitiesKHR& can)
        {
            const VkSurfaceFormatKHR format = chooseFormat(screen);
            VkSwapchainCreateInfoKHR info{};
            CORE_ASSERT(screen.surface != VK_NULL_HANDLE);
            CORE_ASSERT((can.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT) != 0);
            info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
            info.surface = screen.surface;
            info.minImageCount = std::max(PICTURES, can.minImageCount);
            info.minImageCount = can.maxImageCount > 0 ? std::min(info.minImageCount, can.maxImageCount) : info.minImageCount;
            info.imageFormat = format.format;
            info.imageColorSpace = format.colorSpace;
            info.imageExtent = chooseSize(screen, can);
            info.imageArrayLayers = 1;
            info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
            info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
            const bool canStayUpright = (can.supportedTransforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR) != 0;
            info.preTransform = canStayUpright ? VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR : can.currentTransform;
            const bool canBeOpaque = (can.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR) != 0;
            info.compositeAlpha = canBeOpaque ? VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR : VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR;
            info.presentMode = chooseMode(screen);
            info.clipped = VK_TRUE;
            info.oldSwapchain = screen.swapchain;
            return info;
        }

        // False as well while the window is minimized, when there's nothing to show
        bool makeSwapchain(Screen& screen)
        {
            const Device& gpu = device();
            VkSurfaceCapabilitiesKHR can{};
            CORE_ASSERT(screen.surface != VK_NULL_HANDLE);
            const VkResult result = gpu.vk.getPhysicalDeviceSurfaceCapabilitiesKHR(gpu.card, screen.surface, &can);
            if (!worked(result, "Couldn't ask what the window can show"))
            {
                return false;
            }
            const VkSwapchainCreateInfoKHR info = describeSwapchain(screen, can);
            if (info.imageExtent.width == 0 || info.imageExtent.height == 0 || info.imageFormat == VK_FORMAT_UNDEFINED)
            {
                return false;
            }
            CORE_ASSERT(info.surface == screen.surface);
            submit(Wait::FOR_CARD);
            if (!worked(gpu.vk.deviceWaitIdle(gpu.device), "Couldn't wait for the graphics card"))
            {
                return false;
            }
            freePictures(screen);
            VkSwapchainKHR made = VK_NULL_HANDLE;
            const bool isMade = worked(gpu.vk.createSwapchainKHR(gpu.device, &info, nullptr, &made), "Couldn't connect to the screen");
            gpu.vk.destroySwapchainKHR(gpu.device, screen.swapchain, nullptr);
            screen.swapchain = isMade ? made : VK_NULL_HANDLE;
            screen.format = info.imageFormat;
            screen.size = info.imageExtent;
            screen.isStale = !isMade || !makePictures(screen);
            return !screen.isStale;
        }

        // False while there's nothing to show the picture on
        bool checkScreen(Screen& screen)
        {
            SDL_Window* pWindow = screen.pWindow;
            void* pSystemWindow = findSystemWindow(pWindow);
            if (pSystemWindow == nullptr && core::IS_ANDROID)
            {
                return false;
            }
            if (pSystemWindow != screen.pSystemWindow || screen.isLost || screen.surface == VK_NULL_HANDLE)
            {
                submit(Wait::FOR_CARD);
                closeScreen(screen);
                if (!makeSurface(screen, pWindow))
                {
                    return false;
                }
            }
            int width = 0;
            int height = 0;
            if (SDL_GetWindowSizeInPixels(pWindow, &width, &height))
            {
                screen.isStale = screen.isStale || (std::uint32_t)width != screen.size.width || (std::uint32_t)height != screen.size.height;
            }
            CORE_ASSERT(screen.surface != VK_NULL_HANDLE);
            CORE_ASSERT(!screen.isLost);
            return !screen.isStale || makeSwapchain(screen);
        }

        void noteResult(Screen& screen, VkResult result)
        {
            CORE_ASSERT(screen.swapchain != VK_NULL_HANDLE);
            if (result == VK_ERROR_SURFACE_LOST_KHR)
            {
                screen.isStale = true;
                screen.isLost = true;
            }
            else if (result == VK_ERROR_OUT_OF_DATE_KHR || (result == VK_SUBOPTIMAL_KHR && !core::IS_ANDROID)) // Which Android says whenever it's turned
            {
                screen.isStale = true;
            }
            else
            {
                (void)worked(result, "Couldn't show a picture on the screen"); // The next one might be
            }
        }

        // False when there's no picture to draw on
        bool acquire(Screen& screen)
        {
            Device& gpu = device();
            if (!checkScreen(screen) || !openBatch())
            {
                return false;
            }
            CORE_ASSERT(gpu.current.acquired != VK_NULL_HANDLE);
            const VkResult result =
                gpu.vk.acquireNextImageKHR(gpu.device, screen.swapchain, LONGEST_WAIT, gpu.current.acquired, VK_NULL_HANDLE, &screen.current);
            if (result != VK_SUCCESS)
            {
                noteResult(screen, result);
            }
            CORE_ASSERT(screen.current < screen.images.size());
            gpu.current.pScreen = result == VK_SUCCESS || result == VK_SUBOPTIMAL_KHR ? &screen : nullptr;
            return gpu.current.pScreen != nullptr;
        }

        void moveScreen(VkCommandBuffer commands, const Screen& screen, VkImageLayout from, VkImageLayout to)
        {
            const Device& gpu = device();
            const bool isLast = to == VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
            CORE_ASSERT(commands != VK_NULL_HANDLE);
            CORE_ASSERT(screen.current < screen.images.size());
            VkImageMemoryBarrier barrier{};
            barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
            barrier.srcAccessMask = isLast ? VK_ACCESS_TRANSFER_WRITE_BIT : 0;
            barrier.dstAccessMask = isLast ? 0 : VK_ACCESS_TRANSFER_WRITE_BIT;
            barrier.oldLayout = from;
            barrier.newLayout = to;
            barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            barrier.image = screen.images[screen.current];
            barrier.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
            const VkPipelineStageFlags after = isLast ? VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT : VK_PIPELINE_STAGE_TRANSFER_BIT;
            gpu.vk.cmdPipelineBarrier(commands, VK_PIPELINE_STAGE_TRANSFER_BIT, after, 0, 0, nullptr, 0, nullptr, 1, &barrier);
        }

        void copyToScreen(VkCommandBuffer commands, const Screen& screen, Texture* pPicture)
        {
            const Device& gpu = device();
            const VkExtent2D size = screen.size;
            CORE_ASSERT(size.width > 0 && size.height > 0);
            moveScreen(commands, screen, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            if (CORE_ASSERT(pPicture != nullptr))
            {
                VkImageBlit blit{};
                blit.srcSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 };
                blit.srcOffsets[0] = { 0, pPicture->shape.height, 0 };
                blit.srcOffsets[1] = { pPicture->shape.width, 0, 1 };
                blit.dstSubresource = blit.srcSubresource;
                blit.dstOffsets[1] = { (std::int32_t)size.width, (std::int32_t)size.height, 1 };
                pPicture->lastUse = gpu.batch;
                moveLayout(commands, *pPicture, pPicture->rest, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
                gpu.vk.cmdBlitImage(commands, pPicture->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, screen.images[screen.current],
                                    VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blit, VK_FILTER_NEAREST);
                moveLayout(commands, *pPicture, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, pPicture->rest);
            }
            moveScreen(commands, screen, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
        }

        void show(Screen& screen)
        {
            const Device& gpu = device();
            VkPresentInfoKHR info{};
            CORE_ASSERT(screen.current < screen.rendered.size());
            info.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
            info.waitSemaphoreCount = 1;
            info.pWaitSemaphores = &screen.rendered[screen.current];
            info.swapchainCount = 1;
            info.pSwapchains = &screen.swapchain;
            info.pImageIndices = &screen.current;
            noteResult(screen, gpu.vk.queuePresentKHR(gpu.queue, &info));
        }
    }

    bool makeSurface(Screen& screen, SDL_Window* pWindow)
    {
        const Device& gpu = device();
        CORE_ASSERT(pWindow != nullptr);
        CORE_ASSERT(screen.surface == VK_NULL_HANDLE);
        screen.pWindow = pWindow;
        screen.pSystemWindow = findSystemWindow(pWindow);
        screen.isLost = false;
        return SDL_Vulkan_CreateSurface(pWindow, gpu.instance, nullptr, &screen.surface);
    }

    // Once the card has nothing left to do
    void closeScreen(Screen& screen)
    {
        const Device& gpu = device();
        CORE_ASSERT(gpu.sent.empty());
        (void)worked(gpu.vk.deviceWaitIdle(gpu.device), "Couldn't wait for the graphics card"); // It's let go of either way
        freePictures(screen);
        gpu.vk.destroySwapchainKHR(gpu.device, screen.swapchain, nullptr);
        gpu.vk.destroySurfaceKHR(gpu.instance, screen.surface, nullptr);
        screen = {};
        CORE_ASSERT(screen.swapchain == VK_NULL_HANDLE);
    }

    void setScreenSync(ScreenSync sync)
    {
        Device& gpu = device();
        CORE_ASSERT(sync == ScreenSync::WAIT || sync == ScreenSync::IGNORE);
        gpu.screen.isStale = gpu.screen.isStale || gpu.sync != sync;
        gpu.sync = sync;
    }

    void present()
    {
        Device& gpu = device();
        if (!CORE_ASSERT(isOpen()))
        {
            return;
        }
        if (gpu.target != WINDOW || gpu.calls.empty())
        {
            endPass();
        }
        waitForFrames(MOST_FRAMES_QUEUED);
        // A headset shows its own pictures, and the window behind them is never seen
        const bool isSeen = !(core::IS_ANDROID && gpu.hasDrawnEyes) && acquire(gpu.screen);
        if (isSeen)
        {
            VkCommandBuffer commands = gpu.current.screen;
            beginTimedScreen(commands);
            if (!drawToScreen(commands))
            {
                copyToScreen(commands, gpu.screen, findTexture(resolve(WINDOW)));
            }
        }
        endPass();
        finishTimer(isSeen ? gpu.current.screen : VK_NULL_HANDLE);
        if (openBatch())
        {
            gpu.current.isFrame = true;
        }
        submit(Wait::NO);
        if (isSeen)
        {
            show(gpu.screen);
        }
        gpu.isWindowChecked = false;
        gpu.isWindowResized = false;
        gpu.hasDrawnEyes = false;
    }

    bool openWindow(SDL_Window* pWindow)
    {
        Device& gpu = device();
        if (!CORE_ASSERT(isOpen()) || !CORE_ASSERT(pWindow != nullptr && pWindow != gpu.pWindow) || gpu.otherScreens.contains(pWindow))
        {
            return false;
        }
        Screen& screen = gpu.otherScreens[pWindow];
        VkBool32 canShow = VK_FALSE;
        if (!makeSurface(screen, pWindow) ||
            !worked(gpu.vk.getPhysicalDeviceSurfaceSupportKHR(gpu.card, gpu.queueFamily, screen.surface, &canShow), "Couldn't ask about a window") || canShow == VK_FALSE)
        {
            warn("The graphics card can't draw on another window");
            closeWindow(pWindow);
            return false;
        }
        return true;
    }

    void closeWindow(SDL_Window* pWindow)
    {
        Device& gpu = device();
        const auto it = gpu.otherScreens.find(pWindow);
        if (it == gpu.otherScreens.end())
        {
            return;
        }
        CORE_ASSERT(isOpen());
        submit(Wait::FOR_CARD);
        closeScreen(it->second);
        gpu.otherScreens.erase(it);
        CORE_ASSERT(!gpu.otherScreens.contains(pWindow));
    }

    void showInWindow(SDL_Window* pWindow, unsigned int target)
    {
        Device& gpu = device();
        const auto it = gpu.otherScreens.find(pWindow);
        CORE_ASSERT(target != WINDOW);
        if (!CORE_ASSERT(it != gpu.otherScreens.end()))
        {
            return;
        }
        Texture* pPicture = findTexture(resolve(target));
        if (pPicture == nullptr || !acquire(it->second)) // As when it's minimized
        {
            return;
        }
        copyToScreen(gpu.current.screen, it->second, pPicture);
        submit(Wait::NO);
        show(it->second);
    }

    void finishWindows()
    {
        const Device& gpu = device();
        if (CORE_ASSERT(isOpen()) && !gpu.otherScreens.empty())
        {
            submit(Wait::FOR_CARD);
            (void)worked(gpu.vk.deviceWaitIdle(gpu.device), "Couldn't wait for the graphics card"); // The next frame would say so too
        }
    }
}
