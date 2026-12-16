#include "core/Assert.h"

#include <array>
#include <atomic>
#include <cstdio>

namespace core
{
    namespace
    {
        // Enough to show what went wrong without a check that fails every frame filling the log
        constexpr int MAX_LOGGED = 32;

        std::atomic<int> sNumFailed{ 0 };
        std::array<FailedAssert, MAX_KEPT_ASSERTS> sFailed{};
    }

    void reportFailedAssert(const char* pCondition, const char* pFile, int line)
    {
        const int numBefore = sNumFailed.fetch_add(1);
        if (numBefore < MAX_KEPT_ASSERTS)
        {
            sFailed[(std::size_t)numBefore] = { pCondition, pFile, line };
        }
        if (numBefore < MAX_LOGGED)
        {
            std::fprintf(stderr, "Check failed: %s (%s:%d)\n", pCondition, pFile, line);
        }
        if (numBefore == MAX_LOGGED)
        {
            std::fprintf(stderr, "More checks failed; the rest aren't logged\n");
        }
    }

    int getNumFailedAsserts()
    {
        return sNumFailed.load();
    }

    FailedAssert getFailedAssert(int number)
    {
        return number >= 0 && number < MAX_KEPT_ASSERTS ? sFailed[(std::size_t)number] : FailedAssert();
    }

    void resetFailedAsserts()
    {
        sNumFailed.store(0);
    }
}
