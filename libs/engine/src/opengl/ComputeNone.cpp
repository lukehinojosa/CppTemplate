#include "engine/Graphics.h"

namespace engine::graphics
{
    bool hasCompute()
    {
        return false; // WebGL never got them
    }

    unsigned int makeComputeShader(const char*)
    {
        return 0;
    }

    void freeComputeShader(unsigned int)
    {
    }

    bool setComputeValue(unsigned int, const char*, const void*, std::size_t, int)
    {
        return false;
    }

    bool giveBuffer(unsigned int, const char*, unsigned int)
    {
        return false;
    }

    bool giveTexture(unsigned int, const char*, unsigned int)
    {
        return false;
    }

    bool givePicture(unsigned int, const char*, unsigned int)
    {
        return false;
    }

    void compute(unsigned int, const std::array<std::uint32_t, 3>&)
    {
    }

    unsigned int makeSharedBuffer(const void*, std::size_t)
    {
        return 0;
    }

    void updateSharedBuffer(unsigned int, const void*, std::size_t, std::size_t)
    {
    }

    void freeSharedBuffer(unsigned int)
    {
    }

    unsigned int makeComputePicture(Part, Colors)
    {
        return 0;
    }

    void freeComputePicture(unsigned int)
    {
    }

    unsigned int makeBufferReader(std::size_t)
    {
        return 0;
    }

    void freeBufferReader(unsigned int)
    {
    }

    bool startReadingBuffer(unsigned int, unsigned int, std::size_t, std::size_t)
    {
        return false;
    }

    bool finishReadingBuffer(unsigned int, std::size_t, bool, const std::function<void(const void* pFound)>&)
    {
        return false;
    }

    void drawCounted(unsigned int, unsigned int, std::size_t)
    {
    }
}
