#include "engine/CodeLibrary.h"

#include <array>

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_loadso.h>

#include <core/Assert.h>

namespace engine
{
    core::Result<CodeLibrary> CodeLibrary::load(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        CodeLibrary library;
        library.mpHandle = SDL_LoadObject(path.c_str());
        if (!library.isLoaded())
        {
            return core::Result<CodeLibrary>::failure("couldn't load " + path + ": " + SDL_GetError());
        }
        CORE_ASSERT(library.isLoaded());
        return library;
    }

    bool CodeLibrary::runMain() const
    {
        using Main = int(int, char**);
        if (!CORE_ASSERT(isLoaded()))
        {
            return false;
        }
        Main* pMain = reinterpret_cast<Main*>(SDL_LoadFunction((SDL_SharedObject*)mpHandle, "main"));
        if (pMain == nullptr)
        {
            return false;
        }
        std::string name = "game";
        std::array<char*, 2> arguments = { name.data(), nullptr };
        return pMain(1, arguments.data()) == 0;
    }
}
