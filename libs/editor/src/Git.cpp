#include "editor/Git.h"

#include <cstddef>
#include <cstdio>
#include <memory>

#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_process.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_stdinc.h>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr const char* DRIVER = "merge.engine-scene.driver";
        constexpr const char* ATTRIBUTES = "# Scenes and prefabs are merged object by object. \"engine git setup\" has Git do that.\n"
                                           "*.scene merge=engine-scene\n"
                                           "*.prefab merge=engine-scene\n";

        struct Freer
        {
            void operator()(void* pText) const { SDL_free(pText); }
        };
        struct Closer
        {
            void operator()(std::FILE* pFile) const { (void)std::fclose(pFile); }
        };
        struct Ender
        {
            void operator()(SDL_Process* pProcess) const { SDL_DestroyProcess(pProcess); }
        };

        std::string readFile(const std::string& path)
        {
            std::size_t size = 0;
            CORE_ASSERT(!path.empty());
            const std::unique_ptr<void, Freer> pText(SDL_LoadFile(path.c_str(), &size));
            return pText != nullptr ? std::string((const char*)pText.get(), size) : std::string();
        }

        // Git runs this in a shell. If the engine isn't there, or can't read a file, Git merges it line by line as usual.
        std::string makeDriver(const std::string& command)
        {
            CORE_ASSERT(!command.empty());
            return "\"" + command + "\" scene merge \"%O\" \"%A\" \"%B\" %P %X %Y; code=$?; if [ $code -gt 1 ]; then git merge-file --marker-size=%L \"%A\" \"%O\" \"%B\"; else exit $code; fi";
        }
    }

    std::optional<std::string> askGit(const std::string& folder, const std::vector<std::string>& arguments)
    {
        std::vector<const char*> texts = { "git", "-C", folder.c_str() };
        for (const std::string& argument : arguments)
        {
            texts.push_back(argument.c_str());
        }
        texts.push_back(nullptr);
        CORE_ASSERT(!folder.empty());
        CORE_ASSERT(!arguments.empty());
        const SDL_PropertiesID wanted = SDL_CreateProperties();
        SDL_SetPointerProperty(wanted, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, (void*)texts.data());
        SDL_SetNumberProperty(wanted, SDL_PROP_PROCESS_CREATE_STDOUT_NUMBER, SDL_PROCESS_STDIO_APP);
        SDL_SetNumberProperty(wanted, SDL_PROP_PROCESS_CREATE_STDERR_NUMBER, SDL_PROCESS_STDIO_NULL);
        const std::unique_ptr<SDL_Process, Ender> pProcess(SDL_CreateProcessWithProperties(wanted));
        SDL_DestroyProperties(wanted);
        if (pProcess == nullptr)
        {
            return std::nullopt;
        }
        std::size_t size = 0;
        int code = 1;
        const std::unique_ptr<void, Freer> pSaid(SDL_ReadProcess(pProcess.get(), &size, &code));
        return code == 0 && pSaid != nullptr ? std::optional<std::string>(std::string((const char*)pSaid.get(), size)) : std::nullopt;
    }

    bool isInGit(const std::string& folder)
    {
        const std::optional<std::string> said = askGit(folder, { "rev-parse", "--is-inside-work-tree" });
        return said.has_value() && said->starts_with("true");
    }

    bool canGitMerge(const std::string& folder, const std::string& command)
    {
        CORE_ASSERT(!command.empty());
        const std::optional<std::string> driver = askGit(folder, { "config", "--get", DRIVER });
        const std::string attributes = readFile(folder + "/.gitattributes");
        CORE_ASSERT(!driver.has_value() || !driver->empty());
        return driver.has_value() && driver->starts_with(makeDriver(command)) && attributes.find("*.scene merge=engine-scene") != std::string::npos;
    }

    core::Result<bool> setUpGit(const std::string& folder, const std::string& command)
    {
        using Outcome = core::Result<bool>;
        if (!isInGit(folder))
        {
            return Outcome::failure("Git isn't installed, or doesn't keep " + folder);
        }
        const std::string path = folder + "/.gitattributes";
        std::string text = readFile(path);
        if (text.find("*.scene merge=engine-scene") == std::string::npos)
        {
            text += (text.empty() || text.ends_with('\n') ? "" : "\n") + std::string(ATTRIBUTES);
            const std::unique_ptr<std::FILE, Closer> pFile(std::fopen(path.c_str(), "wb"));
            if (pFile == nullptr || std::fwrite(text.data(), 1, text.size(), pFile.get()) != text.size())
            {
                return Outcome::failure("couldn't write to " + path);
            }
        }
        const std::vector<std::vector<std::string>> settings = {
            { "config", "merge.engine-scene.name", "Scenes and prefabs, object by object" },
            { "config", "merge.engine-scene.recursive", "binary" },
            { "config", DRIVER, makeDriver(command) },
        };
        for (const std::vector<std::string>& setting : settings)
        {
            if (!askGit(folder, setting).has_value())
            {
                return Outcome::failure("Git wouldn't change its settings for this copy of the project");
            }
        }
        CORE_ASSERT(canGitMerge(folder, command));
        CORE_ASSERT(!text.empty());
        return true;
    }
}
