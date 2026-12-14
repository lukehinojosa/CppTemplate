#pragma once

#include <string>
#include <utility>

#include "Assert.h"

namespace core
{
    // What a function that can fail gives back: its value, or the reason there isn't one
    template<typename T>
    class [[nodiscard]] Result
    {
    public:
        Result(T value) : mValue(std::move(value)), mIsOk(true) {}

        static Result failure(std::string error)
        {
            Result result;
            result.mError = std::move(error);
            return result;
        }

        [[nodiscard]] bool isOk() const { return mIsOk; }
        explicit operator bool() const { return mIsOk; }

        // Check isOk() first; after a failure this is an empty T
        const T& getValue() const
        {
            CORE_ASSERT(mIsOk);
            return mValue;
        }

        // Moves the value out, for when it's large
        T takeValue()
        {
            CORE_ASSERT(mIsOk);
            return std::move(mValue);
        }

        const std::string& getError() const { return mError; }

    private:
        Result() = default;

        T mValue{};
        std::string mError;
        bool mIsOk = false;
    };
}
