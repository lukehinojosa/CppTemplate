#pragma once

#include <memory>
#include <string>
#include <vector>

struct SDL_Process;

namespace engine
{
    // Another program, run beside this one while it carries on, as the editor does to build games. Not in browsers or on
    // Android.
    class ChildProgram
    {
    public:
        struct Variable
        {
            std::string name;
            std::string value;
        };

        ChildProgram();
        ~ChildProgram();
        ChildProgram(const ChildProgram&) = delete;
        ChildProgram& operator=(const ChildProgram&) = delete;

        // The program, then what it's given. Variables are put in its environment, on top of this program's own.
        [[nodiscard]] bool start(const std::vector<std::string>& arguments, const std::vector<Variable>& variables);
        // The lines it has written since the last time, with errors among them
        std::vector<std::string> readLines();
        // Ends it before it's done, on Windows with whatever it has started itself
        void stop();

        // Until it has ended and all of its lines have been read
        [[nodiscard]] bool isRunning() const { return mpProcess != nullptr; }
        // Once it has ended. Nought usually means that all went well.
        int getExitCode() const { return mExitCode; }

    private:
        struct Closer
        {
            void operator()(SDL_Process* pProcess) const;
        };

        std::unique_ptr<SDL_Process, Closer> mpProcess;
        std::shared_ptr<void> mpJob; // What Windows needs to end all of it at once, or null
        std::string mUnfinished; // The start of a line whose end hasn't come yet
        int mExitCode = 0;
    };
}
