#pragma once

#include <string>
#include <vector>

namespace engine
{
    // What the game was doing when it crashed, which it writes to a file as it goes down. Game starts this by itself; see
    // GameConfig::crashReports. "When a game crashes" in the README says how to read one.
    struct CrashReport
    {
        std::string name; // Of its file, which has the date in it
        std::string text;
    };

    struct CrashSettings
    {
        std::string title;
        std::string version;
        std::string folder = "crashes"; // In the one the game can write to
    };

    void startCrashReports(const CrashSettings& settings);

    // Something worth knowing in a report, such as which level it is. The same name again replaces it.
    void noteForCrash(const std::string& name, const std::string& value);

    // Those from before, newest first. A game can ask the player whether to send one, or say where it is.
    std::vector<CrashReport> findCrashReports(const std::string& folder = "crashes");
    void removeCrashReports(const std::string& folder = "crashes");

    // To see that reports work, on each kind of device
    void crashOnPurpose();
}
