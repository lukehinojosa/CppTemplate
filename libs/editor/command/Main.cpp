#include <algorithm>
#include <charconv>
#include <chrono>
#include <cstdio>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <thread>
#include <vector>

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_stdinc.h>

#include <core/Assert.h>
#include <editor/Connection.h>
#include <editor/Git.h>
#include <editor/Launch.h>
#include <editor/PlainText.h>

#include "Rebuild.h"
#include "SceneFiles.h"

// The engine command: passes what's typed on to the editor that's open, which knows every command there is, and prints
// what it answers. See "The command line" in the README.
namespace
{
    constexpr int FAILED = 1;
    constexpr int MISTYPED = 2;
    constexpr int NO_EDITOR = 3;
    constexpr int TOO_LATE = 4;
    constexpr double USUAL_SECONDS = 300.0;
    constexpr double SECONDS_TO_START = 60.0;
    constexpr std::chrono::milliseconds NAP(100);

    struct Wish
    {
        std::vector<std::string> words;
        double seconds = USUAL_SECONDS;
        bool isForProgram = false;
        bool isWaiting = true;
        std::string problem;
    };

    // What the build says about where things are
    struct Place
    {
        std::string folder; // Of the editor's own files
        std::string editor; // The program
        core::Data all; // Of what the build says
    };

    Wish readWish(const std::vector<std::string>& arguments)
    {
        Wish wish;
        for (std::size_t i = 0; i < arguments.size(); i++)
        {
            const std::string& word = arguments[i];
            if (word == "--json")
            {
                wish.isForProgram = true;
            }
            else if (word == "--no-wait")
            {
                wish.isWaiting = false;
            }
            else if (word == "--timeout")
            {
                const std::string number = i + 1 < arguments.size() ? arguments[++i] : std::string();
                const std::from_chars_result result = std::from_chars(number.data(), number.data() + number.size(), wish.seconds);
                const bool isWhole = result.ec == std::errc() && result.ptr == number.data() + number.size();
                wish.problem = isWhole && wish.seconds > 0.0 && wish.seconds < 1.0e6 ? wish.problem : "--timeout needs how many seconds to wait";
            }
            else
            {
                wish.words.push_back(word);
            }
        }
        CORE_ASSERT(wish.words.size() <= arguments.size());
        CORE_ASSERT(!wish.problem.empty() || wish.seconds > 0.0);
        return wish;
    }

    Place findPlace()
    {
        const char* pFolder = SDL_GetBasePath();
        std::size_t size = 0;
        void* pText = CORE_ASSERT(pFolder != nullptr) ? SDL_LoadFile((std::string(pFolder) + "editor.json").c_str(), &size) : nullptr;
        if (pText == nullptr)
        {
            return {};
        }
        const core::Result<core::Data> read = core::Data::read({ (const char*)pText, size });
        SDL_free(pText);
        if (!read.isOk() || !read.getValue().has("folder"))
        {
            return {};
        }
        CORE_ASSERT(read.getValue().has("editor"));
        return { read.getValue().get("folder").getText() + "/.editor", read.getValue().get("editor").getText(), read.getValue() };
    }

    int print(const Wish& wish, int code, const core::Data& data)
    {
        CORE_ASSERT(code >= 0);
        std::FILE* pTo = code == 0 || wish.isForProgram ? stdout : stderr;
        core::Data shown = data;
        if (code != 0 && wish.isForProgram)
        {
            shown = core::Data::makeGroup();
            shown.set("error", data);
        }
        const std::string text = wish.isForProgram ? shown.write() + "\n" : editor::writePlainly(shown);
        CORE_ASSERT(pTo != nullptr);
        (void)std::fputs(text.c_str(), pTo);
        return code;
    }

    core::Data makeQuestion(const Wish& wish, const std::vector<std::string>& words)
    {
        core::Data question = core::Data::makeGroup();
        core::Data list = core::Data::makeList();
        for (const std::string& word : words)
        {
            list.add(word);
        }
        std::error_code error;
        question.set("words", std::move(list));
        question.set("folder", std::filesystem::current_path(error).generic_string());
        question.set("json", wish.isForProgram);
        question.set("wait", wish.isWaiting);
        CORE_ASSERT(!error);
        CORE_ASSERT(question.get("words").getCount() == words.size());
        return question;
    }

    // Asks the editor, and gives what this program should return
    int run(const Wish& wish, const Place& place, const std::vector<std::string>& words)
    {
        CORE_ASSERT(!place.folder.empty());
        const core::Result<editor::Door> door = editor::readDoor(place.folder);
        const editor::Answer answer = door.isOk() ? editor::ask(door.getValue(), makeQuestion(wish, words), wish.seconds) : editor::Answer{ editor::Trouble::NOBODY, {} };
        switch (answer.trouble)
        {
            case editor::Trouble::NOBODY: return print(wish, NO_EDITOR, "No editor is open. \"engine open\" starts it.");
            case editor::Trouble::LEFT: return print(wish, FAILED, "The editor closed before it had answered.");
            case editor::Trouble::LATE: return print(wish, TOO_LATE, "The editor is still at it. \"engine editor status\" says how it's doing, and --timeout gives it longer.");
            case editor::Trouble::NONE: break;
        }
        const int code = (int)answer.data.get("code").getWhole(FAILED);
        CORE_ASSERT(code >= 0);
        return print(wish, code, answer.data.get(code == 0 ? "value" : "error"));
    }

    bool isThere(const Place& place)
    {
        CORE_ASSERT(!place.folder.empty());
        const core::Result<editor::Door> door = editor::readDoor(place.folder);
        Wish wish;
        CORE_ASSERT(wish.isWaiting);
        return door.isOk() && editor::ask(door.getValue(), makeQuestion(wish, { "editor", "status" }), 1.0).trouble == editor::Trouble::NONE;
    }

    // "engine rebuild", with the name of a project or nothing: closes the editor if it's open, builds it and that project,
    // and opens it again. Only the editor can say what was open, so it gives the project itself when it starts this.
    int rebuildEditor(const Wish& wish, const Place& place)
    {
        CORE_ASSERT(!wish.words.empty());
        if (wish.words.size() > 2)
        {
            return print(wish, MISTYPED, "Use it like this: engine rebuild [project]");
        }
        const bool isAlone = !isThere(place);
        const int code = isAlone ? 0 : run(wish, place, { "editor", "quit" });
        if (code != 0 && isThere(place)) // It may have been closing already
        {
            return code;
        }
        const std::string project = wish.words.size() > 1 ? wish.words[1] : std::string();
        const RebuildOutcome outcome = rebuild(place.all, project);
        const bool isOpen = outcome != RebuildOutcome::GONE && editor::launch(project.empty() ? std::vector<std::string>{ place.editor } : std::vector<std::string>{ place.editor, project });
        if (!isOpen)
        {
            print(wish, FAILED, "The editor couldn't be built, and the old one is gone. The lines above say why.");
            waitForEnter();
        }
        return outcome == RebuildOutcome::BUILT && isOpen ? 0 : FAILED;
    }

    // "engine open", with the name of a project or nothing for the last one. This and rebuilding need no editor yet.
    int openEditor(const Wish& wish, const Place& place)
    {
        CORE_ASSERT(!wish.words.empty());
        CORE_ASSERT(!place.folder.empty());
        const std::string project = wish.words.size() > 1 ? wish.words[1] : std::string();
        if (wish.words.size() > 2)
        {
            return print(wish, MISTYPED, "Use it like this: engine open [project]");
        }
        if (!isThere(place))
        {
            if (!editor::launch(project.empty() ? std::vector<std::string>{ place.editor } : std::vector<std::string>{ place.editor, project }))
            {
                return print(wish, NO_EDITOR, "Couldn't start " + place.editor);
            }
            const std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now() + std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>(SECONDS_TO_START));
            bool isOpen = isThere(place);
            // Bounded: by the time it has to start
            while (!isOpen && std::chrono::steady_clock::now() < end)
            {
                std::this_thread::sleep_for(NAP);
                isOpen = isThere(place);
            }
        }
        const std::vector<std::string> status = { "editor", "status" };
        const std::vector<std::string> open = { "project", "open", project };
        return run(wish, place, project.empty() ? status : open);
    }
}

// Those about files rather than what's open, which need no editor. Nothing when it isn't one of them.
std::optional<int> runAlone(const Wish& wish)
{
    const std::string group = !wish.words.empty() ? wish.words[0] : std::string();
    const std::string name = wish.words.size() > 1 ? wish.words[1] : std::string();
    const std::vector<std::string> given(wish.words.begin() + (std::ptrdiff_t)std::min<std::size_t>(wish.words.size(), 2), wish.words.end());
    CORE_ASSERT(given.size() <= wish.words.size());
    if (group == "scene" && name == "merge")
    {
        const bool isFine = given.size() >= 3 && given.size() <= 6;
        return isFine ? mergeSceneFiles(given) : print(wish, MISTYPED, "Use it like this: engine scene merge <file both started with> <file to merge into> <other file>");
    }
    if (group == "scene" && name == "diff")
    {
        if (given.size() > 2)
        {
            return print(wish, MISTYPED, "Use it like this: engine scene diff [file] [commit or older file]");
        }
        const core::Result<core::Data> compared = compareSceneFiles(given);
        const bool isSame = compared.isOk() && compared.getValue().getCount() == 0 && !wish.isForProgram;
        if (compared.isOk() && compared.getValue().isGroup() && !isSame && !wish.isForProgram)
        {
            const core::Data& files = compared.getValue();
            for (std::size_t i = 0; i < files.getCount(); i++) // Each file's changes under its name
            {
                (void)print(wish, 0, core::Data((i > 0 ? "\n" : "") + files.getName(i)));
                (void)print(wish, 0, files.at(i));
            }
            return 0;
        }
        return !compared.isOk() ? print(wish, FAILED, compared.getError()) : print(wish, 0, isSame ? core::Data("Nothing has changed") : compared.getValue());
    }
    CORE_ASSERT(group != "scene" || name != "diff");
    return std::nullopt;
}

int setUpGit(const Wish& wish, const Place& place)
{
    const std::string folder = place.all.get("folder").getText();
    CORE_ASSERT(!folder.empty());
    const core::Result<bool> done = editor::setUpGit(folder, place.all.get("command").getText());
    CORE_ASSERT(wish.words.size() == 2);
    return done.isOk() ? print(wish, 0, "Git merges scenes and prefabs object by object from now on, in this copy of the project") : print(wish, FAILED, done.getError());
}

int main(int count, char** pArguments)
{
    const Wish wish = readWish({ pArguments + 1, pArguments + count });
    const Place place = findPlace();
    if (!wish.problem.empty())
    {
        return print(wish, MISTYPED, wish.problem);
    }
    if (const std::optional<int> code = runAlone(wish))
    {
        return *code;
    }
    if (place.folder.empty())
    {
        return print(wish, NO_EDITOR, "editor.json isn't beside this program, so it doesn't know where the editor is. Building makes it.");
    }
    if (!wish.words.empty() && wish.words.front() == "open")
    {
        return openEditor(wish, place);
    }
    if (!wish.words.empty() && wish.words.front() == "rebuild")
    {
        return rebuildEditor(wish, place);
    }
    if (wish.words == std::vector<std::string>{ "git", "setup" })
    {
        return setUpGit(wish, place);
    }
    return run(wish, place, wish.words);
}
