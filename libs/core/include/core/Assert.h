#pragma once

namespace core
{
    // Logs a failed CORE_ASSERT and counts it
    void reportFailedAssert(const char* pCondition, const char* pFile, int line);

    // Always false, so CORE_ASSERT can be used as a condition. Inline, so compilers and clang-tidy can see that.
    [[nodiscard]] inline bool assertFailed(const char* pCondition, const char* pFile, int line)
    {
        reportFailedAssert(pCondition, pFile, line);
        return false;
    }

    // Failed checks since the program started or resetFailedAsserts() was called
    [[nodiscard]] int getNumFailedAsserts();

    // The first few of them, for crash reports
    struct FailedAssert
    {
        const char* pCondition = "";
        const char* pFile = "";
        int line = 0;
    };
    constexpr int MAX_KEPT_ASSERTS = 16;
    FailedAssert getFailedAssert(int number);
    void resetFailedAsserts();
}

// True when the check holds. Otherwise logs it and is false, so the caller can back out: if (!CORE_ASSERT(x)) return.
// On in every build, so conditions must be cheap and change nothing.
#define CORE_ASSERT(condition) (static_cast<bool>(condition) || core::assertFailed(#condition, __FILE__, __LINE__))
