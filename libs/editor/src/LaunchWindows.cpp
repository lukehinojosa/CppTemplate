#include "editor/Launch.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <core/Assert.h>

namespace editor
{
    bool launch(const std::vector<std::string>& arguments, bool hasTerminal)
    {
        if (!CORE_ASSERT(!arguments.empty()))
        {
            return false;
        }
        std::string line;
        for (const std::string& argument : arguments)
        {
            if (argument.find('"') != std::string::npos)
            {
                return false;
            }
            line += (line.empty() ? "\"" : " \"") + argument + "\"";
        }
        CORE_ASSERT(!line.empty());
        STARTUPINFOA startup{};
        startup.cb = sizeof(startup);
        PROCESS_INFORMATION process{};
        if (CreateProcessA(nullptr, line.data(), nullptr, nullptr, FALSE, hasTerminal ? CREATE_NEW_CONSOLE : CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process) == FALSE)
        {
            return false;
        }
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
        return true;
    }
}
