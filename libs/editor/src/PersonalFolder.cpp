#include "editor/PersonalFolder.h"

#include <memory>

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_stdinc.h>

namespace editor
{
    namespace
    {
        struct SdlFree
        {
            void operator()(char* pText) const { SDL_free(pText); }
        };
    }

    std::string findPersonalFolder()
    {
        const std::unique_ptr<char, SdlFree> pFolder(SDL_GetPrefPath("CppTemplate", "editor"));
        return pFolder != nullptr ? std::string(pFolder.get()) : std::string();
    }
}
