#include "engine/GraphicsBufferManager.h"

#include "core/Assert.h"

namespace engine
{
    GraphicsBuffer* GraphicsBufferManager::loadBuffer(const std::string& key, const std::string& filename)
    {
        std::unique_ptr<GraphicsBuffer> pBuffer = std::make_unique<GraphicsBuffer>(filename);
        if (!pBuffer->isValid())
        {
            return nullptr;
        }
        return addBuffer(key, std::move(pBuffer));
    }

    GraphicsBuffer* GraphicsBufferManager::addBuffer(const std::string& key, std::unique_ptr<GraphicsBuffer> pBuffer)
    {
        if (!CORE_ASSERT(pBuffer != nullptr) || !CORE_ASSERT(!key.empty()))
        {
            return nullptr;
        }
        GraphicsBuffer* pRaw = pBuffer.get();
        mBuffers[key] = std::move(pBuffer);
        return pRaw;
    }

    GraphicsBuffer* GraphicsBufferManager::getBuffer(const std::string& key) const
    {
        auto it = mBuffers.find(key);
        return it == mBuffers.end() ? nullptr : it->second.get();
    }

    void GraphicsBufferManager::deleteBuffer(const std::string& key)
    {
        mBuffers.erase(key);
    }

    void GraphicsBufferManager::clear()
    {
        mBuffers.clear();
    }
}
