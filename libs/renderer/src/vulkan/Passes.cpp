#include <algorithm>

#include <core/Assert.h>

#include "Device.h"

namespace renderer
{
    namespace
    {
        constexpr std::size_t MOST_PASSES = 200; // More of either means something changes every frame that shouldn't
        constexpr std::size_t MOST_FRAMEBUFFERS = 1000;
        constexpr std::uint32_t BOTH_EYES = 0b11;

        bool isSameKind(const PassKind& a, const PassKind& b)
        {
            return a.target.colorFormat == b.target.colorFormat && a.target.depthFormat == b.target.depthFormat && a.target.samples == b.target.samples &&
                   a.target.pictures == b.target.pictures && a.target.hasDensity == b.target.hasDensity && a.colorStart == b.colorStart &&
                   a.colorEnd == b.colorEnd && a.depthStart == b.depthStart && a.depthEnd == b.depthEnd && a.colorRest == b.colorRest &&
                   a.depthRest == b.depthRest && a.resolvedRest == b.resolvedRest && a.keepsDepth == b.keepsDepth;
        }

        VkAttachmentDescription describePicture(std::uint32_t format, std::uint8_t samples, Start start, End end, VkImageLayout rest)
        {
            CORE_ASSERT(format != 0);
            CORE_ASSERT(rest != VK_IMAGE_LAYOUT_UNDEFINED);
            VkAttachmentDescription picture{};
            picture.format = (VkFormat)format;
            picture.samples = toSampleCount(samples);
            picture.loadOp = start == Start::KEEP ? VK_ATTACHMENT_LOAD_OP_LOAD : start == Start::CLEAR ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_DONT_CARE;
            picture.storeOp = end == End::KEEP ? VK_ATTACHMENT_STORE_OP_STORE : VK_ATTACHMENT_STORE_OP_DONT_CARE;
            picture.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
            picture.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
            picture.initialLayout = start == Start::KEEP ? rest : VK_IMAGE_LAYOUT_UNDEFINED;
            picture.finalLayout = rest;
            return picture;
        }

        // Passes wait for each other's pictures, and for shaders and copies that use them
        std::array<VkSubpassDependency, 2> describeOrder()
        {
            constexpr VkPipelineStageFlags DRAWING =
                VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
            constexpr VkPipelineStageFlags READING = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT;
            constexpr VkAccessFlags WRITES = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
            constexpr VkAccessFlags READS = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
            std::array<VkSubpassDependency, 2> order{};
            order[0] = { VK_SUBPASS_EXTERNAL, 0, DRAWING | READING, DRAWING, WRITES | VK_ACCESS_TRANSFER_WRITE_BIT, WRITES | READS, 0 };
            order[1] = { 0, VK_SUBPASS_EXTERNAL, DRAWING, DRAWING | READING, WRITES, WRITES | READS | VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_TRANSFER_READ_BIT, 0 };
            return order;
        }

        // Every picture in the order findFramebuffer gives them, and the parts they play
        struct PassParts
        {
            std::array<VkAttachmentDescription, 4> pictures{};
            std::uint32_t count = 0;
            VkAttachmentReference color{ VK_ATTACHMENT_UNUSED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
            VkAttachmentReference depth{ VK_ATTACHMENT_UNUSED, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL };
            VkAttachmentReference resolved{ VK_ATTACHMENT_UNUSED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
            VkAttachmentReference density{ VK_ATTACHMENT_UNUSED, VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT };
        };

        PassParts describeParts(const PassKind& kind)
        {
            PassParts parts;
            const TargetKind& target = kind.target;
            CORE_ASSERT(target.colorFormat != 0 || target.depthFormat != 0);
            if (target.colorFormat != 0)
            {
                parts.color.attachment = parts.count;
                parts.pictures[parts.count++] = describePicture(target.colorFormat, target.samples, kind.colorStart, kind.colorEnd, kind.colorRest);
            }
            if (target.depthFormat != 0)
            {
                parts.depth.attachment = parts.count;
                parts.pictures[parts.count++] = describePicture(target.depthFormat, target.samples, kind.depthStart, kind.depthEnd, kind.depthRest);
            }
            if (target.colorFormat != 0 && target.samples > 1)
            {
                parts.resolved.attachment = parts.count;
                parts.pictures[parts.count++] = describePicture(target.colorFormat, 1, Start::IGNORE, End::KEEP, kind.resolvedRest);
            }
            if (target.hasDensity != 0)
            {
                parts.density.attachment = parts.count;
                parts.pictures[parts.count++] =
                    describePicture(VK_FORMAT_R8G8_UNORM, 1, Start::KEEP, End::FORGET, VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT);
            }
            CORE_ASSERT(parts.count > 0);
            return parts;
        }

        VkAttachmentReference2KHR describeUse(const VkAttachmentReference& use, VkImageAspectFlags part)
        {
            CORE_ASSERT(part != 0);
            CORE_ASSERT(use.layout != VK_IMAGE_LAYOUT_UNDEFINED);
            return { VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2_KHR, nullptr, use.attachment, use.layout, part };
        }

        // The same pass as makePass() makes, but it also puts the depth in a picture with one sample each as it ends. That
        // takes the newer way to describe one.
        VkRenderPass makeKeepingPass(const PassKind& kind)
        {
            Device& gpu = device();
            const PassParts parts = describeParts(kind);
            std::array<VkAttachmentDescription2KHR, 5> pictures{};
            CORE_ASSERT(gpu.canKeepDepth && parts.count < pictures.size());
            CORE_ASSERT(kind.target.pictures == EYES && kind.target.samples > 1);
            const VkAttachmentDescription kept = describePicture(kind.target.depthFormat, 1, Start::IGNORE, End::KEEP, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            for (std::uint32_t i = 0; i <= parts.count; i++)
            {
                const VkAttachmentDescription& from = i < parts.count ? parts.pictures[i] : kept;
                pictures[i] = { VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2_KHR, nullptr, from.flags, from.format, from.samples, from.loadOp, from.storeOp,
                                from.stencilLoadOp, from.stencilStoreOp, from.initialLayout, from.finalLayout };
            }
            const VkAttachmentReference2KHR color = describeUse(parts.color, VK_IMAGE_ASPECT_COLOR_BIT);
            const VkAttachmentReference2KHR resolved = describeUse(parts.resolved, VK_IMAGE_ASPECT_COLOR_BIT);
            const VkAttachmentReference2KHR depth = describeUse(parts.depth, VK_IMAGE_ASPECT_DEPTH_BIT);
            const VkAttachmentReference2KHR keptDepth = describeUse({ parts.count, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL }, VK_IMAGE_ASPECT_DEPTH_BIT);
            const VkSubpassDescriptionDepthStencilResolveKHR keeping{ VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_DEPTH_STENCIL_RESOLVE_KHR, nullptr,
                                                                      VK_RESOLVE_MODE_SAMPLE_ZERO_BIT_KHR, VK_RESOLVE_MODE_NONE_KHR, &keptDepth };
            VkSubpassDescription2KHR step{};
            step.sType = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_2_KHR;
            step.pNext = &keeping;
            step.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
            step.viewMask = BOTH_EYES;
            step.colorAttachmentCount = 1;
            step.pColorAttachments = &color;
            step.pResolveAttachments = &resolved;
            step.pDepthStencilAttachment = &depth;
            std::array<VkSubpassDependency2KHR, 2> order{};
            const std::array<VkSubpassDependency, 2> plain = describeOrder();
            for (std::size_t i = 0; i < order.size(); i++)
            {
                order[i] = { VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2_KHR, nullptr, plain[i].srcSubpass, plain[i].dstSubpass, plain[i].srcStageMask,
                             plain[i].dstStageMask, plain[i].srcAccessMask, plain[i].dstAccessMask, plain[i].dependencyFlags, 0 };
            }
            const VkRenderPassFragmentDensityMapCreateInfoEXT density{ VK_STRUCTURE_TYPE_RENDER_PASS_FRAGMENT_DENSITY_MAP_CREATE_INFO_EXT, nullptr, parts.density };
            const VkRenderPassCreateInfo2KHR info{ VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO_2_KHR, kind.target.hasDensity != 0 ? &density : nullptr, 0,
                                                   parts.count + 1, pictures.data(), 1, &step, (std::uint32_t)order.size(), order.data(), 1, &BOTH_EYES };
            VkRenderPass pass = VK_NULL_HANDLE;
            return worked(gpu.vk.createRenderPass2KHR(gpu.device, &info, nullptr, &pass), "Couldn't make a pass that keeps its depth") ? pass : VK_NULL_HANDLE;
        }

        VkRenderPass makePass(const PassKind& kind)
        {
            Device& gpu = device();
            const PassParts parts = describeParts(kind);
            const std::array<VkSubpassDependency, 2> order = describeOrder();
            const bool isForEyes = kind.target.pictures > 1;
            CORE_ASSERT(!isForEyes || gpu.canDrawBothEyes);
            VkSubpassDescription step{};
            step.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
            step.colorAttachmentCount = kind.target.colorFormat != 0 ? 1 : 0;
            step.pColorAttachments = &parts.color;
            step.pResolveAttachments = kind.target.samples > 1 ? &parts.resolved : nullptr;
            step.pDepthStencilAttachment = &parts.depth;
            VkRenderPassMultiviewCreateInfo eyes{};
            eyes.sType = VK_STRUCTURE_TYPE_RENDER_PASS_MULTIVIEW_CREATE_INFO;
            eyes.subpassCount = 1;
            eyes.pViewMasks = &BOTH_EYES;
            eyes.correlationMaskCount = 1;
            eyes.pCorrelationMasks = &BOTH_EYES;
            VkRenderPassFragmentDensityMapCreateInfoEXT density{};
            density.sType = VK_STRUCTURE_TYPE_RENDER_PASS_FRAGMENT_DENSITY_MAP_CREATE_INFO_EXT;
            density.pNext = isForEyes ? &eyes : nullptr;
            density.fragmentDensityMapAttachment = parts.density;
            VkRenderPassCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
            info.pNext = kind.target.hasDensity != 0 ? (const void*)&density : density.pNext;
            info.attachmentCount = parts.count;
            info.pAttachments = parts.pictures.data();
            info.subpassCount = 1;
            info.pSubpasses = &step;
            info.dependencyCount = (std::uint32_t)order.size();
            info.pDependencies = order.data();
            VkRenderPass pass = VK_NULL_HANDLE;
            CORE_ASSERT(gpu.device != VK_NULL_HANDLE);
            return worked(gpu.vk.createRenderPass(gpu.device, &info, nullptr, &pass), "Couldn't make a pass") ? pass : VK_NULL_HANDLE;
        }
    }

    VkRenderPass findPass(const PassKind& kind)
    {
        Device& gpu = device();
        for (const Pass& known : gpu.passes)
        {
            if (isSameKind(known.kind, kind))
            {
                return known.pass;
            }
        }
        const VkRenderPass pass = kind.keepsDepth ? makeKeepingPass(kind) : makePass(kind);
        if (pass != VK_NULL_HANDLE)
        {
            gpu.passes.push_back({ kind, pass });
        }
        CORE_ASSERT(gpu.passes.size() < MOST_PASSES);
        return pass;
    }

    VkFramebuffer findFramebuffer(const PassPictures& pictures, VkRenderPass pass)
    {
        Device& gpu = device();
        CORE_ASSERT(pictures.width > 0 && pictures.height > 0);
        CORE_ASSERT(gpu.framebuffers.size() < MOST_FRAMEBUFFERS);
        for (const Framebuffer& known : gpu.framebuffers)
        {
            if (known.pictures == pictures)
            {
                return known.framebuffer;
            }
        }
        std::array<VkImageView, 5> views{};
        std::uint32_t count = 0;
        for (VkImageView view : { pictures.color, pictures.depth, pictures.resolved, pictures.density, pictures.keptDepth })
        {
            if (view != VK_NULL_HANDLE)
            {
                views[count++] = view;
            }
        }
        VkFramebufferCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        info.renderPass = pass;
        info.attachmentCount = count;
        info.pAttachments = views.data();
        info.width = pictures.width;
        info.height = pictures.height;
        info.layers = 1;
        VkFramebuffer framebuffer = VK_NULL_HANDLE;
        if (!worked(gpu.vk.createFramebuffer(gpu.device, &info, nullptr, &framebuffer), "Couldn't make a framebuffer"))
        {
            return VK_NULL_HANDLE;
        }
        gpu.framebuffers.push_back({ pictures, framebuffer });
        return framebuffer;
    }

    void dropFramebuffers(VkImageView view)
    {
        Device& gpu = device();
        if (view == VK_NULL_HANDLE)
        {
            return;
        }
        Garbage& garbage = getGarbage();
        CORE_ASSERT(gpu.device != VK_NULL_HANDLE);
        std::erase_if(gpu.framebuffers, [&garbage, view](const Framebuffer& old)
        {
            const PassPictures& with = old.pictures;
            const bool isDone = with.color == view || with.depth == view || with.resolved == view || with.density == view || with.keptDepth == view;
            if (isDone)
            {
                garbage.framebuffers.push_back(old.framebuffer);
            }
            return isDone;
        });
    }
}
