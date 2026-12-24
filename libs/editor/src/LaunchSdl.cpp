#include "editor/Launch.h"

#include <SDL3/SDL_process.h>
#include <SDL3/SDL_properties.h>

#include <core/Assert.h>

namespace editor
{
    bool launch(const std::vector<std::string>& arguments, bool)
    {
        CORE_ASSERT(!arguments.empty());
        std::vector<const char*> texts;
        texts.reserve(arguments.size() + 1);
        for (const std::string& argument : arguments)
        {
            texts.push_back(argument.c_str());
        }
        texts.push_back(nullptr);
        CORE_ASSERT(texts.size() == arguments.size() + 1);
        const SDL_PropertiesID wanted = SDL_CreateProperties();
        SDL_SetPointerProperty(wanted, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, (void*)texts.data());
        SDL_SetBooleanProperty(wanted, SDL_PROP_PROCESS_CREATE_BACKGROUND_BOOLEAN, true);
        SDL_Process* pProcess = SDL_CreateProcessWithProperties(wanted);
        SDL_DestroyProperties(wanted);
        SDL_DestroyProcess(pProcess);
        return pProcess != nullptr;
    }
}
