#pragma once

#include <string>

// Small things every game needs
namespace engine
{
    // Any whole number from the lowest to the highest, both included
    int randomInt(int lowest, int highest);
    // The same seed gives the same numbers again
    void setRandomSeed(unsigned int seed);

    // Text with numbers in it, with the same % codes as printf
    std::string format(const char* pFormat, ...);

    // To the console and, in browsers, the developer tools. They take the same % codes.
    void logInfo(const char* pFormat, ...);
    void logWarning(const char* pFormat, ...);

    // In pixels
    [[nodiscard]] bool isWindowOpen();
    int getWindowWidth();
    int getWindowHeight();
    int getFps();
    // Seconds since the window opened
    double getTime();

    // Where the game can write files, ending in a slash: beside the program on desktop, the app's own storage on Android
    std::string getWritableFolder();
}
