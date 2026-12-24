#include "engine/ChildProgram.h"

#include <array>

#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_process.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_stdinc.h>

#include <core/Assert.h>

#include "ProgramJob.h"

namespace engine
{
    ChildProgram::ChildProgram() = default;
    ChildProgram::~ChildProgram() = default;

    void ChildProgram::Closer::operator()(SDL_Process* pProcess) const
    {
        SDL_DestroyProcess(pProcess); // Which lets it carry on by itself
    }

    bool ChildProgram::start(const std::vector<std::string>& arguments, const std::vector<Variable>& variables)
    {
        if (!CORE_ASSERT(!arguments.empty()) || !CORE_ASSERT(!isRunning()))
        {
            return false;
        }
        std::vector<const char*> texts;
        texts.reserve(arguments.size() + 1);
        for (const std::string& argument : arguments)
        {
            texts.push_back(argument.c_str());
        }
        texts.push_back(nullptr);
        SDL_Environment* pEnvironment = SDL_CreateEnvironment(true);
        for (const Variable& variable : variables)
        {
            SDL_SetEnvironmentVariable(pEnvironment, variable.name.c_str(), variable.value.c_str(), true);
        }
        const SDL_PropertiesID wanted = SDL_CreateProperties();
        SDL_SetPointerProperty(wanted, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, (void*)texts.data());
        SDL_SetPointerProperty(wanted, SDL_PROP_PROCESS_CREATE_ENVIRONMENT_POINTER, pEnvironment);
        SDL_SetNumberProperty(wanted, SDL_PROP_PROCESS_CREATE_STDOUT_NUMBER, SDL_PROCESS_STDIO_APP);
        SDL_SetBooleanProperty(wanted, SDL_PROP_PROCESS_CREATE_STDERR_TO_STDOUT_BOOLEAN, true);
        mpProcess.reset(SDL_CreateProcessWithProperties(wanted));
        SDL_DestroyProperties(wanted);
        SDL_DestroyEnvironment(pEnvironment);
        mUnfinished.clear();
        mExitCode = 0;
        mpJob = isRunning() ? makeJob((unsigned long)SDL_GetNumberProperty(SDL_GetProcessProperties(mpProcess.get()), SDL_PROP_PROCESS_PID_NUMBER, 0)) : nullptr;
        return isRunning();
    }

    void ChildProgram::stop()
    {
        if (!isRunning())
        {
            return;
        }
        endJob(mpJob.get());
        CORE_ASSERT(mpProcess != nullptr);
        SDL_KillProcess(mpProcess.get(), true);
        mpProcess.reset();
        mpJob.reset();
        mUnfinished.clear();
        mExitCode = 1;
        CORE_ASSERT(!isRunning());
    }

    std::vector<std::string> ChildProgram::readLines()
    {
        std::vector<std::string> lines;
        if (!isRunning())
        {
            return lines;
        }
        const bool hasEnded = SDL_WaitProcess(mpProcess.get(), false, &mExitCode); // Asked first, so nothing it wrote is missed
        SDL_IOStream* pOutput = SDL_GetProcessOutput(mpProcess.get());
        CORE_ASSERT(pOutput != nullptr);
        std::array<char, 4096> part{};
        std::size_t got = pOutput != nullptr ? SDL_ReadIO(pOutput, part.data(), part.size()) : 0;
        // Bounded: by what it has written so far
        while (got > 0)
        {
            mUnfinished.append(part.data(), got);
            got = SDL_ReadIO(pOutput, part.data(), part.size());
        }
        std::size_t start = 0;
        std::size_t end = mUnfinished.find('\n');
        // Bounded: by the length of what was read
        while (end != std::string::npos)
        {
            const bool hasReturn = end > start && mUnfinished[end - 1] == '\r';
            lines.push_back(mUnfinished.substr(start, end - start - (hasReturn ? 1 : 0)));
            start = end + 1;
            end = mUnfinished.find('\n', start);
        }
        mUnfinished.erase(0, start);
        if (hasEnded)
        {
            if (!mUnfinished.empty())
            {
                lines.push_back(std::move(mUnfinished));
            }
            mpProcess.reset();
            mpJob.reset();
        }
        CORE_ASSERT(hasEnded != isRunning());
        return lines;
    }
}
