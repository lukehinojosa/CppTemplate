#pragma once

#include <string>
#include <vector>

namespace editor
{
    // Somewhere in a file of code, such as where a compiler found a mistake
    struct CodePlace
    {
        std::string path; // Empty when there's none
        int line = 0; // From 1, or 0 when only the file is known
        int column = 0;
    };

    // The first place that a line of a build's names, as any of the compilers and CMake write it
    CodePlace findCodePlace(const std::string& line);

    // Where a kind of component lists that it tells of an event or hears it, or else where that component is. Both are by the
    // names that scenes have. Looks through those folders, and the path starts with one of them.
    CodePlace findConnection(const std::vector<std::string>& folders, const std::string& component, const std::string& event);

    // What to start to see a file at a line, for a program such as CLion or Visual Studio Code
    std::vector<std::string> makeCodeArguments(const std::string& program, const std::string& path, int line);
}
