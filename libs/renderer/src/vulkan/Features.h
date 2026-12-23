#pragma once

#include <vector>

#include <vulkan/vulkan_core.h>

namespace renderer
{
    // What the card can do beyond the least that Vulkan asks for, in structures that each point at the next
    class Features
    {
    public:
        Features() = default;
        Features(const Features&) = delete;
        Features& operator=(const Features&) = delete;

        // Asks the card, given the names of the extensions that will be turned on
        void read(const std::vector<const char*>& names, bool wantsDensity, bool wantsRays);
        [[nodiscard]] bool canDrawBothEyes() const;
        [[nodiscard]] bool hasDensity() const { return mHasDensity; }
        [[nodiscard]] bool hasRays() const { return mHasRays; }
        // Leaves only what's worth turning on
        void trim();
        [[nodiscard]] const VkPhysicalDeviceFeatures2& get() const { return mBase; }

    private:
        void link(const std::vector<const char*>& names);
        void linkNew(const std::vector<const char*>& names, void* pLast);
        void linkOld(const std::vector<const char*>& names, void* pLast);
        [[nodiscard]] bool areRaysEnough() const;
        void trimNew();
        void trimOld();

        bool mIsNew = false; // Whether each version's are in one structure, which upscalers need more of
        bool mHasDensity = false;
        bool mHasRays = false;
        VkPhysicalDeviceFeatures2 mBase{};
        VkPhysicalDeviceVulkan11Features mFirst{};
        VkPhysicalDeviceVulkan12Features mSecond{};
        VkPhysicalDeviceVulkan13Features mThird{};
        VkPhysicalDeviceMutableDescriptorTypeFeaturesEXT mMutable{};
        VkPhysicalDeviceCooperativeMatrixFeaturesKHR mMatrices{};
        VkPhysicalDeviceMultiviewFeatures mBothEyes{};
        VkPhysicalDeviceTimelineSemaphoreFeatures mSharing{}; // Headsets' software waits for pictures with it
        VkPhysicalDeviceFragmentDensityMapFeaturesEXT mDensity{};
        VkPhysicalDeviceRayQueryFeaturesKHR mRays{};
        VkPhysicalDeviceAccelerationStructureFeaturesKHR mStructures{};
        VkPhysicalDeviceDescriptorIndexingFeatures mTextures{};
        VkPhysicalDeviceBufferDeviceAddressFeatures mAddresses{};
    };
}
