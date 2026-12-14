#include "gpu/Compute.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

#include "core/Assert.h"

namespace gpu
{
    namespace
    {
        constexpr std::uint32_t MAX_GROUPS_PER_DIMENSION = 65535;

        WGPUStringView view(const char* text)
        {
            return WGPUStringView{ text, text != nullptr ? WGPU_STRLEN : 0 };
        }

        std::uint64_t roundUp4(std::uint64_t size)
        {
            return (size + 3) & ~std::uint64_t(3);
        }
    }

    Buffer::~Buffer()
    {
        release();
    }

    Buffer::Buffer(Buffer&& other) noexcept : mBuffer(std::exchange(other.mBuffer, nullptr)), mSize(std::exchange(other.mSize, 0))
    {
    }

    Buffer& Buffer::operator=(Buffer&& other) noexcept
    {
        if (this != &other)
        {
            release();
            mBuffer = std::exchange(other.mBuffer, nullptr);
            mSize = std::exchange(other.mSize, 0);
        }
        return *this;
    }

    bool Buffer::create(const Context& context, std::uint64_t size, WGPUBufferUsage usage, const char* label)
    {
        if (!CORE_ASSERT(usage != 0) || !CORE_ASSERT(size < (1ull << 40)))
        {
            return false;
        }

        release();
        if (!context.isReady())
        {
            return false;
        }
        WGPUBufferDescriptor descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
        descriptor.label = view(label);
        descriptor.size = roundUp4(std::max<std::uint64_t>(size, 4));
        descriptor.usage = usage;
        mBuffer = wgpuDeviceCreateBuffer(context.getDevice(), &descriptor);
        mSize = mBuffer != nullptr ? descriptor.size : 0;
        return mBuffer != nullptr;
    }

    void Buffer::release()
    {
        if (mBuffer != nullptr)
        {
            wgpuBufferDestroy(mBuffer);
            wgpuBufferRelease(mBuffer);
            mBuffer = nullptr;
        }
        mSize = 0;
    }

    void Buffer::write(const Context& context, std::uint64_t offset, const void* pData, std::uint64_t size)
    {
        if (size == 0 || !CORE_ASSERT(mBuffer != nullptr) || !CORE_ASSERT(pData != nullptr) || !CORE_ASSERT(offset + size <= mSize))
        {
            return;
        }
        wgpuQueueWriteBuffer(context.getQueue(), mBuffer, offset, pData, (size_t)roundUp4(size));
    }

    ShaderModule::~ShaderModule()
    {
        if (mModule != nullptr)
        {
            wgpuShaderModuleRelease(mModule);
        }
    }

    bool ShaderModule::load(const Context& context, const std::string& wgsl, const char* label)
    {
        if (!CORE_ASSERT(!wgsl.empty()) || !CORE_ASSERT(wgsl.size() < 1024 * 1024))
        {
            return false;
        }
        if (mModule != nullptr)
        {
            wgpuShaderModuleRelease(mModule);
            mModule = nullptr;
        }
        if (!context.isReady())
        {
            return false;
        }
        WGPUShaderSourceWGSL source = WGPU_SHADER_SOURCE_WGSL_INIT;
        source.code = WGPUStringView{ wgsl.data(), wgsl.size() };
        WGPUShaderModuleDescriptor descriptor = WGPU_SHADER_MODULE_DESCRIPTOR_INIT;
        descriptor.nextInChain = &source.chain;
        descriptor.label = view(label);
        mModule = wgpuDeviceCreateShaderModule(context.getDevice(), &descriptor);
        return mModule != nullptr;
    }

    ComputeProgram::~ComputeProgram()
    {
        if (mPipeline != nullptr)
        {
            wgpuComputePipelineRelease(mPipeline);
        }
    }

    bool ComputeProgram::create(const Context& context, const ShaderModule& module, const char* entryPoint)
    {
        if (!CORE_ASSERT(entryPoint != nullptr))
        {
            return false;
        }
        if (mPipeline != nullptr)
        {
            wgpuComputePipelineRelease(mPipeline);
            mPipeline = nullptr;
        }
        if (!context.isReady() || module.get() == nullptr)
        {
            return false;
        }
        WGPUComputePipelineDescriptor descriptor = WGPU_COMPUTE_PIPELINE_DESCRIPTOR_INIT;
        descriptor.label = view(entryPoint);
        descriptor.compute.module = module.get();
        descriptor.compute.entryPoint = view(entryPoint);
        mPipeline = wgpuDeviceCreateComputePipeline(context.getDevice(), &descriptor);
        return mPipeline != nullptr;
    }

    BindGroup ComputeProgram::makeBindGroup(const Context& context, std::initializer_list<BufferBinding> bindings) const
    {
        return makeBindGroup(context, std::vector<BufferBinding>(bindings));
    }

    BindGroup ComputeProgram::makeBindGroup(const Context& context, const std::vector<BufferBinding>& bindings) const
    {
        if (!CORE_ASSERT(mPipeline != nullptr) || !CORE_ASSERT(!bindings.empty()))
        {
            return BindGroup();
        }

        std::vector<WGPUBindGroupEntry> entries;
        entries.reserve(bindings.size());
        for (const BufferBinding& binding : bindings)
        {
            if (!CORE_ASSERT(binding.pBuffer != nullptr) || !CORE_ASSERT(binding.pBuffer->get() != nullptr))
            {
                return BindGroup();
            }
            WGPUBindGroupEntry entry = WGPU_BIND_GROUP_ENTRY_INIT;
            entry.binding = binding.binding;
            entry.buffer = binding.pBuffer->get();
            entry.offset = binding.offset;
            entry.size = binding.size;
            entries.push_back(entry);
        }

        WGPUBindGroupLayout layout = wgpuComputePipelineGetBindGroupLayout(mPipeline, 0);
        WGPUBindGroupDescriptor descriptor = WGPU_BIND_GROUP_DESCRIPTOR_INIT;
        descriptor.layout = layout;
        descriptor.entryCount = entries.size();
        descriptor.entries = entries.data();
        WGPUBindGroup group = wgpuDeviceCreateBindGroup(context.getDevice(), &descriptor);
        wgpuBindGroupLayoutRelease(layout);
        return BindGroup(group);
    }

    CommandList::CommandList(const Context& context) : mQueue(context.getQueue())
    {
        if (context.isReady())
        {
            WGPUCommandEncoderDescriptor descriptor = WGPU_COMMAND_ENCODER_DESCRIPTOR_INIT;
            mEncoder = wgpuDeviceCreateCommandEncoder(context.getDevice(), &descriptor);
        }
    }

    CommandList::~CommandList()
    {
        endPass();
        if (mEncoder != nullptr)
        {
            wgpuCommandEncoderRelease(mEncoder);
        }
    }

    void CommandList::dispatch(const ComputeProgram& program, const BindGroup& bindGroup, std::uint64_t threadCount)
    {
        if (mEncoder == nullptr || threadCount == 0 || !CORE_ASSERT(program.get() != nullptr) || !CORE_ASSERT((bool)bindGroup))
        {
            return;
        }
        if (mPass == nullptr)
        {
            WGPUComputePassDescriptor descriptor = WGPU_COMPUTE_PASS_DESCRIPTOR_INIT;
            mPass = wgpuCommandEncoderBeginComputePass(mEncoder, &descriptor);
        }

        std::uint64_t groups = (threadCount + ComputeProgram::kWorkgroupSize - 1) / ComputeProgram::kWorkgroupSize;
        CORE_ASSERT(groups <= (std::uint64_t)MAX_GROUPS_PER_DIMENSION * MAX_GROUPS_PER_DIMENSION);
        std::uint32_t groupsX = (std::uint32_t)std::min<std::uint64_t>(groups, MAX_GROUPS_PER_DIMENSION);
        std::uint32_t groupsY = (std::uint32_t)((groups + groupsX - 1) / groupsX);

        wgpuComputePassEncoderSetPipeline(mPass, program.get());
        wgpuComputePassEncoderSetBindGroup(mPass, 0, bindGroup.get(), 0, nullptr);
        wgpuComputePassEncoderDispatchWorkgroups(mPass, groupsX, groupsY, 1);
    }

    void CommandList::copy(const Buffer& source, std::uint64_t sourceOffset, const Buffer& destination, std::uint64_t destinationOffset,
                           std::uint64_t size)
    {
        if (mEncoder == nullptr || size == 0 || !CORE_ASSERT(sourceOffset + size <= source.getSize()) ||
            !CORE_ASSERT(destinationOffset + size <= destination.getSize()))
        {
            return;
        }
        endPass();
        wgpuCommandEncoderCopyBufferToBuffer(mEncoder, source.get(), sourceOffset, destination.get(), destinationOffset, roundUp4(size));
    }

    void CommandList::submit()
    {
        if (!CORE_ASSERT(mQueue != nullptr))
        {
            return;
        }
        if (mEncoder == nullptr)
        {
            return;
        }
        endPass();
        WGPUCommandBufferDescriptor descriptor = WGPU_COMMAND_BUFFER_DESCRIPTOR_INIT;
        WGPUCommandBuffer commands = wgpuCommandEncoderFinish(mEncoder, &descriptor);
        wgpuQueueSubmit(mQueue, 1, &commands);
        wgpuCommandBufferRelease(commands);
        wgpuCommandEncoderRelease(mEncoder);
        mEncoder = nullptr;
    }

    void CommandList::endPass()
    {
        if (mPass != nullptr)
        {
            wgpuComputePassEncoderEnd(mPass);
            wgpuComputePassEncoderRelease(mPass);
            mPass = nullptr;
        }
    }

    // Shared with the map callback, which can arrive after the Readback is gone
    struct Readback::Slot
    {
        enum class State
        {
            FREE,
            MAPPING,
            READY
        };

        ~Slot()
        {
            if (buffer != nullptr)
            {
                wgpuBufferRelease(buffer);
            }
        }

        WGPUBuffer buffer = nullptr;
        std::uint64_t capacity = 0;
        std::uint64_t size = 0;
        std::uint64_t serial = 0;
        State state = State::FREE;
        std::shared_ptr<Slot> pKeepAlive; // Points at itself while WebGPU still has to call back
    };

    Readback::Readback()
    {
        mSlots[0] = std::make_shared<Slot>();
        mSlots[1] = std::make_shared<Slot>();
    }

    Readback::~Readback() = default;

    std::shared_ptr<Readback::Slot> Readback::findFree() const
    {
        if (!CORE_ASSERT(mSlots[0] != nullptr && mSlots[1] != nullptr))
        {
            return nullptr;
        }
        for (const std::shared_ptr<Slot>& pSlot : mSlots)
        {
            if (pSlot->state == Slot::State::FREE)
            {
                return pSlot;
            }
        }
        return nullptr;
    }

    bool Readback::reserve(const Context& context, Slot& slot, std::uint64_t size)
    {
        CORE_ASSERT(slot.state == Slot::State::FREE);
        CORE_ASSERT(size % 4 == 0);
        if (slot.capacity >= size)
        {
            return true;
        }

        if (slot.buffer != nullptr)
        {
            wgpuBufferRelease(slot.buffer);
        }
        WGPUBufferDescriptor descriptor = WGPU_BUFFER_DESCRIPTOR_INIT;
        descriptor.label = WGPUStringView{ "gpu::Readback", WGPU_STRLEN };
        descriptor.size = size;
        descriptor.usage = WGPUBufferUsage_MapRead | WGPUBufferUsage_CopyDst;
        slot.buffer = wgpuDeviceCreateBuffer(context.getDevice(), &descriptor);
        slot.capacity = slot.buffer != nullptr ? size : 0;
        return slot.buffer != nullptr;
    }

    void Readback::copyInto(const Context& context, const Slot& slot, std::initializer_list<ReadRange> ranges)
    {
        WGPUCommandEncoderDescriptor encoderDescriptor = WGPU_COMMAND_ENCODER_DESCRIPTOR_INIT;
        WGPUCommandEncoder encoder = wgpuDeviceCreateCommandEncoder(context.getDevice(), &encoderDescriptor);
        if (!CORE_ASSERT(encoder != nullptr))
        {
            return;
        }

        std::uint64_t offset = 0;
        for (const ReadRange& range : ranges)
        {
            if (range.pBuffer != nullptr && range.pBuffer->get() != nullptr && range.size > 0)
            {
                CORE_ASSERT(range.offset + range.size <= range.pBuffer->getSize());
                wgpuCommandEncoderCopyBufferToBuffer(encoder, range.pBuffer->get(), range.offset, slot.buffer, offset,
                                                     roundUp4(range.size));
            }
            offset += roundUp4(range.size);
        }
        CORE_ASSERT(offset <= slot.capacity);

        WGPUCommandBufferDescriptor commandDescriptor = WGPU_COMMAND_BUFFER_DESCRIPTOR_INIT;
        WGPUCommandBuffer commands = wgpuCommandEncoderFinish(encoder, &commandDescriptor);
        wgpuQueueSubmit(context.getQueue(), 1, &commands);
        wgpuCommandBufferRelease(commands);
        wgpuCommandEncoderRelease(encoder);
    }

    void Readback::startMapping(const std::shared_ptr<Slot>& pSlot)
    {
        CORE_ASSERT(pSlot->pKeepAlive == nullptr);
        pSlot->state = Slot::State::MAPPING;
        pSlot->pKeepAlive = pSlot;

        WGPUBufferMapCallbackInfo callback = WGPU_BUFFER_MAP_CALLBACK_INFO_INIT;
        callback.mode = WGPUCallbackMode_AllowProcessEvents;
        callback.callback = &Readback::onMapped;
        callback.userdata1 = pSlot.get();
        wgpuBufferMapAsync(pSlot->buffer, WGPUMapMode_Read, 0, (size_t)pSlot->size, callback);
    }

    std::uint64_t Readback::request(const Context& context, std::initializer_list<ReadRange> ranges)
    {
        std::uint64_t total = 0;
        for (const ReadRange& range : ranges)
        {
            total += roundUp4(range.size);
        }
        if (!context.isReady() || !CORE_ASSERT(total > 0))
        {
            return 0;
        }

        const std::shared_ptr<Slot> pSlot = findFree();
        if (pSlot == nullptr || !reserve(context, *pSlot, total))
        {
            return 0;
        }

        copyInto(context, *pSlot, ranges);
        pSlot->size = total;
        pSlot->serial = mNextSerial;
        mNextSerial++;
        startMapping(pSlot);
        return pSlot->serial;
    }

    void Readback::onMapped(WGPUMapAsyncStatus status, WGPUStringView message, void* pMapped, void*)
    {
        if (!CORE_ASSERT(pMapped != nullptr))
        {
            return;
        }
        // Holds the slot until this function ends, and lets it go afterwards
        const std::shared_ptr<Slot> pSlot = std::move(static_cast<Slot*>(pMapped)->pKeepAlive);
        if (!CORE_ASSERT(pSlot != nullptr) || !CORE_ASSERT(pSlot->state == Slot::State::MAPPING))
        {
            return;
        }

        if (status == WGPUMapAsyncStatus_Success)
        {
            pSlot->state = Slot::State::READY;
            return;
        }
        pSlot->state = Slot::State::FREE;
        if (status != WGPUMapAsyncStatus_Aborted && status != WGPUMapAsyncStatus_CallbackCancelled)
        {
            std::fprintf(stderr, "gpu: readback failed: %s\n", toString(message).c_str());
        }
    }

    Readback::Slot* Readback::findNewest()
    {
        if (!CORE_ASSERT(mLastTakenSerial < mNextSerial))
        {
            return nullptr;
        }

        Slot* pNewest = nullptr;
        for (const std::shared_ptr<Slot>& pSlot : mSlots)
        {
            if (pSlot->state != Slot::State::READY)
            {
                continue;
            }
            if (pSlot->serial <= mLastTakenSerial)
            {
                wgpuBufferUnmap(pSlot->buffer);
                pSlot->state = Slot::State::FREE;
            }
            else if (pNewest == nullptr || pSlot->serial > pNewest->serial)
            {
                pNewest = pSlot.get();
            }
        }
        return pNewest;
    }

    bool Readback::take(std::vector<std::uint8_t>& out, std::uint64_t* pSerial)
    {
        Slot* pNewest = findNewest();
        if (pNewest == nullptr)
        {
            return false;
        }

        CORE_ASSERT(pNewest->serial < mNextSerial);
        mLastTakenSerial = pNewest->serial;
        if (pSerial != nullptr)
        {
            *pSerial = pNewest->serial;
        }
        const void* pData = wgpuBufferGetConstMappedRange(pNewest->buffer, 0, (size_t)pNewest->size);
        if (CORE_ASSERT(pData != nullptr))
        {
            out.resize((size_t)pNewest->size);
            std::memcpy(out.data(), pData, (size_t)pNewest->size);
        }

        // An older finished copy is out of date now, so free it too
        for (const std::shared_ptr<Slot>& pSlot : mSlots)
        {
            if (pSlot->state == Slot::State::READY)
            {
                wgpuBufferUnmap(pSlot->buffer);
                pSlot->state = Slot::State::FREE;
            }
        }
        return pData != nullptr;
    }

    bool Readback::isPending() const
    {
        return mSlots[0]->state != Slot::State::FREE || mSlots[1]->state != Slot::State::FREE;
    }
}
