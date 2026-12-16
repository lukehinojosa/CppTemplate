#include "core/Threads.h"

#include <atomic>
#include <thread>

namespace core
{
    namespace
    {
        std::atomic<std::thread::id> gMainThread = std::this_thread::get_id();
    }

    bool isMainThread()
    {
        return std::this_thread::get_id() == gMainThread.load();
    }

    void becomeMainThread()
    {
        gMainThread.store(std::this_thread::get_id());
    }
}
