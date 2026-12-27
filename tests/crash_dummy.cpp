// Crashes in the way it's asked to, for CrashTests.cpp to read the report it leaves
#include <cstdlib>
#include <cstring>

#include <engine/CrashReports.h>
#include <engine/Tools.h>

namespace
{
    volatile int* pNothing = nullptr;

    // NOLINTNEXTLINE(misc-no-recursion): running out of stack is one of the crashes to report
    int fillStack(int depth)
    {
        volatile char room[4096];
        if (depth < 0)
        {
            return 0;
        }
        room[depth % 4096] = (char)depth;
        return fillStack(depth + 1) + room[depth % 4096];
    }
}

int main(int count, char** ppArguments)
{
    if (count < 2)
    {
        return 1;
    }
    engine::startCrashReports({ "Dummy", "1.2.3", "crashes_test" });
    engine::noteForCrash("Scene", "title");
    engine::noteForCrash("Scene", "level 4");
    for (int i = 0; i < 500; i++)
    {
        engine::logInfo("line %d", i);
    }
    if (std::strcmp(ppArguments[1], "memory") == 0)
    {
        *pNothing = 1;
    }
    if (std::strcmp(ppArguments[1], "stack") == 0)
    {
        return fillStack(0);
    }
    engine::crashOnPurpose();
    return 0;
}
