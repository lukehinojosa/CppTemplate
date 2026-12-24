#pragma once

#include <string>

#include <core/Result.h>

namespace engine
{
    // A library of compiled code that's loaded while the program runs, as the editor does with games. It stays loaded until
    // the program ends, as anything might still be holding on to something of its. Not in browsers or on Android.
    class CodeLibrary
    {
    public:
        // Loading a file that's already loaded gives the same one
        static core::Result<CodeLibrary> load(const std::string& path);

        CodeLibrary() = default;
        [[nodiscard]] bool isLoaded() const { return mpHandle != nullptr; }

        // Runs its main(). False when it hasn't got one, or it fails.
        [[nodiscard]] bool runMain() const;

    private:
        void* mpHandle = nullptr;
    };
}
