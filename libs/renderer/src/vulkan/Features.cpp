#include "Features.h"

#include <algorithm>
#include <cstring>

#include <core/Assert.h>

#include "Device.h"
#include "upscalers/Upscalers.h"

namespace renderer
{
    namespace
    {
        bool isNamed(const std::vector<const char*>& names, const char* pName)
        {
            CORE_ASSERT(pName != nullptr);
            return std::any_of(names.begin(), names.end(), [pName](const char* pOther) { return std::strcmp(pOther, pName) == 0; });
        }

        // Empties a structure, says which it is, and has the last one point at it
        template <typename Structure>
        void add(void*& pLast, Structure& next, VkStructureType type)
        {
            CORE_ASSERT(pLast != nullptr);
            next = {};
            next.sType = type;
            static_cast<VkBaseOutStructure*>(pLast)->pNext = reinterpret_cast<VkBaseOutStructure*>(&next);
            pLast = &next;
        }
    }

    void Features::read(const std::vector<const char*>& names, bool wantsDensity, bool wantsRays)
    {
        const Device& gpu = device();
        CORE_ASSERT(gpu.card != VK_NULL_HANDLE);
        CORE_ASSERT(!names.empty());
        mIsNew = !getUpscalerExtensions().empty() && gpu.properties.apiVersion >= VK_API_VERSION_1_2;
        mHasDensity = wantsDensity;
        mHasRays = wantsRays;
        link(names);
        gpu.vk.getPhysicalDeviceFeatures2(gpu.card, &mBase);
        mHasDensity = mHasDensity && mDensity.fragmentDensityMap == VK_TRUE && mDensity.fragmentDensityMapNonSubsampledImages == VK_TRUE;
        mHasRays = mHasRays && areRaysEnough();
        if (wantsRays && !mHasRays)
        {
            link(names); // Without theirs
            gpu.vk.getPhysicalDeviceFeatures2(gpu.card, &mBase);
        }
    }

    void Features::link(const std::vector<const char*>& names)
    {
        mBase = {};
        mBase.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
        if (mIsNew)
        {
            linkNew(names, &mBase);
        }
        else
        {
            linkOld(names, &mBase);
        }
        CORE_ASSERT(mBase.pNext != nullptr);
        CORE_ASSERT(mBase.sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2);
    }

    void Features::linkNew(const std::vector<const char*>& names, void* pLast)
    {
        CORE_ASSERT(mIsNew);
        add(pLast, mFirst, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES);
        add(pLast, mSecond, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES);
        if (device().properties.apiVersion >= VK_API_VERSION_1_3)
        {
            add(pLast, mThird, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES);
        }
        if (isNamed(names, VK_EXT_MUTABLE_DESCRIPTOR_TYPE_EXTENSION_NAME))
        {
            add(pLast, mMutable, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MUTABLE_DESCRIPTOR_TYPE_FEATURES_EXT);
        }
        if (isNamed(names, VK_KHR_COOPERATIVE_MATRIX_EXTENSION_NAME))
        {
            add(pLast, mMatrices, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_KHR);
        }
        if (mHasDensity)
        {
            add(pLast, mDensity, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_FEATURES_EXT);
        }
        if (mHasRays)
        {
            add(pLast, mRays, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR);
            add(pLast, mStructures, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR);
        }
        CORE_ASSERT(pLast != &mBase);
    }

    void Features::linkOld(const std::vector<const char*>& names, void* pLast)
    {
        CORE_ASSERT(!mIsNew);
        if (isNamed(names, VK_KHR_TIMELINE_SEMAPHORE_EXTENSION_NAME))
        {
            add(pLast, mSharing, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TIMELINE_SEMAPHORE_FEATURES);
        }
        add(pLast, mBothEyes, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_FEATURES);
        if (mHasDensity)
        {
            add(pLast, mDensity, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_DENSITY_MAP_FEATURES_EXT);
        }
        if (mHasRays)
        {
            add(pLast, mRays, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR);
            add(pLast, mStructures, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR);
            add(pLast, mTextures, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES);
            add(pLast, mAddresses, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES);
        }
        CORE_ASSERT(pLast != &mBase);
    }

    bool Features::canDrawBothEyes() const
    {
        CORE_ASSERT(mBase.pNext != nullptr);
        return (mIsNew ? mFirst.multiview : mBothEyes.multiview) == VK_TRUE;
    }

    bool Features::areRaysEnough() const
    {
        const VkBool32 areSome = mIsNew ? mSecond.descriptorBindingPartiallyBound : mTextures.descriptorBindingPartiallyBound;
        const VkBool32 areAny = mIsNew ? mSecond.shaderSampledImageArrayNonUniformIndexing : mTextures.shaderSampledImageArrayNonUniformIndexing;
        const VkBool32 hasAddresses = mIsNew ? mSecond.bufferDeviceAddress : mAddresses.bufferDeviceAddress;
        CORE_ASSERT(mRays.sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR);
        return mRays.rayQuery == VK_TRUE && mStructures.accelerationStructure == VK_TRUE && hasAddresses == VK_TRUE && areSome == VK_TRUE && areAny == VK_TRUE &&
               mBase.features.shaderInt64 == VK_TRUE;
    }

    void Features::trim()
    {
        const VkPhysicalDeviceFeatures all = mBase.features;
        VkPhysicalDeviceFeatures& used = mBase.features;
        CORE_ASSERT(mBase.pNext != nullptr);
        used = {};
        used.samplerAnisotropy = all.samplerAnisotropy;
        used.fillModeNonSolid = all.fillModeNonSolid;
        used.textureCompressionBC = all.textureCompressionBC;
        used.shaderInt64 = mHasRays || mIsNew ? all.shaderInt64 : VK_FALSE;
        mDensity.fragmentDensityMapDynamic = VK_FALSE;
        mStructures.accelerationStructureCaptureReplay = VK_FALSE;
        mStructures.accelerationStructureIndirectBuild = VK_FALSE;
        mStructures.accelerationStructureHostCommands = VK_FALSE;
        mStructures.descriptorBindingAccelerationStructureUpdateAfterBind = VK_FALSE;
        if (mIsNew)
        {
            used.shaderInt16 = all.shaderInt16;
            used.shaderStorageImageExtendedFormats = all.shaderStorageImageExtendedFormats;
            used.shaderStorageImageReadWithoutFormat = all.shaderStorageImageReadWithoutFormat;
            used.shaderStorageImageWriteWithoutFormat = all.shaderStorageImageWriteWithoutFormat;
            trimNew();
        }
        else
        {
            trimOld();
        }
    }

    // Upscalers don't all say what they need, so nearly everything stays on
    void Features::trimNew()
    {
        CORE_ASSERT(mFirst.sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES);
        CORE_ASSERT(mSecond.sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES);
        mFirst.multiviewGeometryShader = VK_FALSE;
        mFirst.multiviewTessellationShader = VK_FALSE;
        mFirst.protectedMemory = VK_FALSE;
        mSecond.bufferDeviceAddressCaptureReplay = VK_FALSE;
        mSecond.bufferDeviceAddressMultiDevice = VK_FALSE;
        mThird.robustImageAccess = VK_FALSE;
        mMatrices.cooperativeMatrixRobustBufferAccess = VK_FALSE;
    }

    void Features::trimOld()
    {
        CORE_ASSERT(mBothEyes.sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MULTIVIEW_FEATURES);
        mBothEyes.multiviewGeometryShader = VK_FALSE;
        mBothEyes.multiviewTessellationShader = VK_FALSE;
        void* pNext = mTextures.pNext;
        mTextures = {};
        mTextures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_INDEXING_FEATURES;
        mTextures.pNext = pNext;
        mTextures.descriptorBindingPartiallyBound = VK_TRUE;
        mTextures.shaderSampledImageArrayNonUniformIndexing = VK_TRUE;
        CORE_ASSERT(!mHasRays || pNext == &mAddresses);
        mAddresses.bufferDeviceAddressCaptureReplay = VK_FALSE;
        mAddresses.bufferDeviceAddressMultiDevice = VK_FALSE;
    }
}
