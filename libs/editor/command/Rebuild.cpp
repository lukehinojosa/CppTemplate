#include "Rebuild.h"

#include <array>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <thread>
#include <vector>

#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_process.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_stdinc.h>

#include <core/Assert.h>

namespace
{
    namespace fs = std::filesystem;

    constexpr int MOST_NAPS = 300;
    constexpr std::chrono::milliseconds NAP(100);

    struct Closer
    {
        void operator()(std::FILE* pFile) const { (void)std::fclose(pFile); }
    };
    using File = std::unique_ptr<std::FILE, Closer>;

    // Windows lets nobody write to a program's files while it runs. The way in is closed a moment before that ends.
    [[nodiscard]] bool isFree(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        std::error_code error;
        if (!fs::exists(path, error))
        {
            return true;
        }
        const File pFile(std::fopen(path.c_str(), "r+b"));
        return pFile != nullptr;
    }

    // Shows what a program writes, and gives how it ended
    int runAndShow(const std::vector<std::string>& arguments, const core::Data& variables, std::string& said)
    {
        CORE_ASSERT(!arguments.empty());
        std::vector<const char*> texts;
        texts.reserve(arguments.size() + 1);
        for (const std::string& argument : arguments)
        {
            texts.push_back(argument.c_str());
        }
        texts.push_back(nullptr);
        SDL_Environment* pEnvironment = SDL_CreateEnvironment(true);
        for (std::size_t i = 0; i < variables.getCount(); i++)
        {
            SDL_SetEnvironmentVariable(pEnvironment, variables.getName(i).c_str(), variables.at(i).getText().c_str(), true);
        }
        const SDL_PropertiesID wanted = SDL_CreateProperties();
        SDL_SetPointerProperty(wanted, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, (void*)texts.data());
        SDL_SetPointerProperty(wanted, SDL_PROP_PROCESS_CREATE_ENVIRONMENT_POINTER, pEnvironment);
        SDL_SetNumberProperty(wanted, SDL_PROP_PROCESS_CREATE_STDOUT_NUMBER, SDL_PROCESS_STDIO_APP);
        SDL_SetBooleanProperty(wanted, SDL_PROP_PROCESS_CREATE_STDERR_TO_STDOUT_BOOLEAN, true);
        SDL_Process* pProcess = SDL_CreateProcessWithProperties(wanted);
        SDL_DestroyProperties(wanted);
        SDL_DestroyEnvironment(pEnvironment);
        if (pProcess == nullptr)
        {
            return -1;
        }
        std::array<char, 4096> part{};
        int code = 0;
        bool hasEnded = false;
        // Bounded: ends when the program does
        while (!hasEnded)
        {
            hasEnded = SDL_WaitProcess(pProcess, false, &code);
            std::size_t got = SDL_ReadIO(SDL_GetProcessOutput(pProcess), part.data(), part.size());
            // Bounded: by what it has written so far
            while (got > 0)
            {
                (void)std::fwrite(part.data(), 1, got, stdout);
                said.append(part.data(), got);
                got = SDL_ReadIO(SDL_GetProcessOutput(pProcess), part.data(), part.size());
            }
            (void)std::fflush(stdout);
            std::this_thread::sleep_for(NAP / 4);
        }
        SDL_DestroyProcess(pProcess);
        CORE_ASSERT(hasEnded);
        return code;
    }

    void keepMistakes(const std::string& path, const std::string& said)
    {
        CORE_ASSERT(!path.empty());
        const File pFile(std::fopen(path.c_str(), "wb"));
        const std::string text = said.empty() ? "CMake Error: it couldn't be started" : said;
        if (pFile != nullptr && std::fwrite(text.data(), 1, text.size(), pFile.get()) != text.size())
        {
            CORE_ASSERT(false);
        }
    }
}

RebuildOutcome rebuild(const core::Data& workplace, const std::string& project)
{
    const std::string engine = workplace.get("engine").getText();
    const std::string editor = workplace.get("editor").getText();
    const std::string self = workplace.get("command").getText();
    const std::string old = self + ".old";
    CORE_ASSERT(!engine.empty() && !editor.empty() && !self.empty());
    for (int i = 0; i < MOST_NAPS && (!isFree(engine) || !isFree(editor)); i++)
    {
        std::this_thread::sleep_for(NAP);
    }
    std::error_code error;
    fs::remove(old, error);
    fs::rename(self, old, error); // As this one is running, and can't be written over
    std::vector<std::string> arguments = { workplace.get("cmake").getText(), "--build", workplace.get("build").getText(), "--target", "editor", "engine_command" };
    if (!project.empty())
    {
        arguments.push_back(project + "_game");
    }
    std::string said;
    const int code = runAndShow(arguments, workplace.get("variables"), said);
    if (!fs::exists(self, error))
    {
        fs::rename(old, self, error);
    }
    if (code != 0)
    {
        keepMistakes(workplace.get("folder").getText() + "/.editor/rebuild.txt", said);
    }
    const bool isThere = fs::exists(engine, error) && fs::exists(editor, error);
    CORE_ASSERT(isThere || code != 0);
    return code == 0 ? RebuildOutcome::BUILT : isThere ? RebuildOutcome::FAILED : RebuildOutcome::GONE;
}

void waitForEnter()
{
    (void)std::fputs("Press Enter to close this.\n", stdout);
    if (std::getchar() == EOF)
    {
        (void)std::fflush(stdout);
    }
}
