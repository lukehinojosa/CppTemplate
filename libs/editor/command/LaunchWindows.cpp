#include "Launch.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <core/Assert.h>

bool launch(const std::string& program, const std::string& argument)
{
    CORE_ASSERT(!program.empty());
    CORE_ASSERT(program.find('"') == std::string::npos);
    if (argument.find('"') != std::string::npos)
    {
        return false;
    }
    std::string line = "\"" + program + "\"" + (argument.empty() ? "" : " \"" + argument + "\"");
    STARTUPINFOA startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (CreateProcessA(program.c_str(), line.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process) == FALSE)
    {
        return false;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}
