#include "Launch.h"

#include <array>

#include <SDL3/SDL_process.h>
#include <SDL3/SDL_properties.h>

#include <core/Assert.h>

bool launch(const std::string& program, const std::string& argument)
{
    CORE_ASSERT(!program.empty());
    std::array<const char*, 3> arguments = { program.c_str(), argument.empty() ? nullptr : argument.c_str(), nullptr };
    CORE_ASSERT(arguments.back() == nullptr);
    const SDL_PropertiesID wanted = SDL_CreateProperties();
    SDL_SetPointerProperty(wanted, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, (void*)arguments.data());
    SDL_SetBooleanProperty(wanted, SDL_PROP_PROCESS_CREATE_BACKGROUND_BOOLEAN, true);
    SDL_Process* pProcess = SDL_CreateProcessWithProperties(wanted);
    SDL_DestroyProperties(wanted);
    SDL_DestroyProcess(pProcess);
    return pProcess != nullptr;
}
