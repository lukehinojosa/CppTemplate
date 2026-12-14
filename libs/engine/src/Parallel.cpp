#include "engine/Parallel.h"

#include <algorithm>
#include <cstdint>
#include <exception>
#include <mutex>

#include <cyclone/threadPool.h>

namespace engine
{
    namespace
    {
        const int kRangesPerThread = 4; // More ranges than threads, so a slow range doesn't leave the rest waiting

        thread_local bool tInParallelFor = false;
    }

    void parallelFor(int count, const std::function<void(int first, int end)>& body, int minPerRange)
    {
        if (count <= 0)
        {
            return;
        }
        // The pool does one loop at a time, so a loop inside another runs on the thread it's already on
        if (tInParallelFor || count / std::max(minPerRange, 1) < 2)
        {
            body(0, count);
            return;
        }

        static cyclone::ThreadPool pool;
        static std::mutex poolMutex;
        if (pool.getThreadCount() == 1)
        {
            body(0, count);
            return;
        }

        const int ranges = std::min(count / std::max(minPerRange, 1), pool.getThreadCount() * kRangesPerThread);
        std::exception_ptr pError;
        std::mutex errorMutex;
        {
            std::lock_guard<std::mutex> lock(poolMutex);
            pool.run(ranges, [&](int range)
            {
                tInParallelFor = true;
                try
                {
                    body((int)((std::int64_t)count * range / ranges), (int)((std::int64_t)count * (range + 1) / ranges));
                }
                catch (...)
                {
                    // Thrown again below, since an exception can't leave a worker thread
                    std::lock_guard<std::mutex> errorLock(errorMutex);
                    if (!pError)
                    {
                        pError = std::current_exception();
                    }
                }
                tInParallelFor = false;
            });
        }
        if (pError)
        {
            std::rethrow_exception(pError);
        }
    }
}
