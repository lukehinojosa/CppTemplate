#pragma once

#include <string>
#include <vector>

#include <engine/ChildProgram.h>

#include "LogKeeper.h"
#include "Projects.h"

namespace editor
{
    // Builds a game while the editor carries on, with what the compiler says going to the Console
    class Builder
    {
    public:
        enum class State
        {
            IDLE,
            BUILDING,
            BUILT, // For one update
            FAILED // For one update
        };

        // What one line of a build is about
        struct Line
        {
            engine::LogLevel level = engine::LogLevel::DETAIL;
            int step = 0; // Of how many, for lines that say
            int steps = 0;
        };
        static Line read(const std::string& line);
        // Without that folder in front of the files it names, which leaves more room for what's wrong
        static std::string shorten(std::string line, const std::string& folder);

        // False when CMake can't be run
        [[nodiscard]] bool start(const Workplace& workplace, const Project& project);
        // Once a frame
        State update(LogKeeper& log);

        [[nodiscard]] bool isBuilding() const { return mProgram.isRunning(); }
        // Such as "12 of 40", or empty before that's known
        std::string getProgress() const;
        // What went wrong the last time, or none if nothing did
        const std::vector<std::string>& getMistakes() const { return mMistakes; }

    private:
        engine::ChildProgram mProgram;
        State mState = State::IDLE;
        std::string mEngineFile; // Its library's name, which can't be replaced while the editor uses it
        std::string mFolder;
        std::vector<std::string> mMistakes;
        int mStep = 0;
        int mSteps = 0;
        bool mNeedsEngine = false;
    };
}
