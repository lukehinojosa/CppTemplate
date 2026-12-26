#include "editor/NewComponent.h"

#include <algorithm>
#include <cctype>
#include <filesystem>

#include <core/Assert.h>
#include <engine/Storage.h>

#include "Files.h"

namespace editor
{
    namespace
    {
        using Outcome = core::Result<std::string>;

        constexpr std::size_t LONGEST = 60;
        constexpr const char* NEW_COMPONENT = R"(#include <objects/GameObject.h>
#include <objects/World.h>

namespace
{
    class NAME : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "NAME";
        static constexpr const char* HELP = "What it does, in a few words";

        // What the Inspector shows, and scenes keep
        void visit(objects::Properties& values) override
        {
            values("speed", mSpeed, { .help = "How fast it goes", .unit = "m/s" });
        }

        void onStart() override
        {
        }

        void onUpdate(float /*dt*/) override
        {
        }

    private:
        float mSpeed = 1.0f;
    };

    const objects::AddComponent<NAME> ADD_NAME;
}
)";

        // With a line for the file at the end of what template_add_game() is given, or empty when that isn't there
        std::string addToBuild(const std::string& cmake, const Project& project, const std::string& file)
        {
            CORE_ASSERT(!file.empty());
            const std::size_t start = cmake.find("template_add_game(" + project.target);
            const std::size_t end = start != std::string::npos ? cmake.find(')', start) : std::string::npos;
            if (end == std::string::npos)
            {
                return {};
            }
            const bool hasReturns = cmake.find("\r\n") != std::string::npos;
            const std::string ending = hasReturns ? "\r\n" : "\n";
            const bool isOnItsOwn = cmake[end - 1] == '\n';
            const std::string line = (isOnItsOwn ? "    " : ending + "    ") + file + ending;
            CORE_ASSERT(end > start);
            return cmake.substr(0, end) + line + cmake.substr(end);
        }
    }

    bool isComponentName(const std::string& name)
    {
        const bool isStartFine = !name.empty() && std::isupper((unsigned char)name.front()) != 0;
        return isStartFine && name.size() <= LONGEST && std::all_of(name.begin(), name.end(), [](char letter) { return std::isalnum((unsigned char)letter) != 0; });
    }

    core::Result<std::string> writeComponent(const Project& project, const std::string& name)
    {
        CORE_ASSERT(!project.folder.empty());
        if (!isComponentName(name))
        {
            return Outcome::failure("a component's name has only letters and numbers, and starts with a capital, such as DoorBell");
        }
        const std::string file = "src/" + name + ".cpp";
        const std::string path = project.folder + "/" + file;
        const std::string list = project.folder + "/CMakeLists.txt";
        const std::string cmake = readWhole(list);
        std::error_code error;
        if (std::filesystem::exists(path, error))
        {
            return Outcome::failure("there's already a " + file);
        }
        if (cmake.find("objects") == std::string::npos)
        {
            return Outcome::failure(project.name + " isn't made of objects yet: its CMakeLists.txt has to link to objects");
        }
        const std::string changed = addToBuild(cmake, project, file);
        if (changed.empty())
        {
            return Outcome::failure("its CMakeLists.txt has no template_add_game(" + project.target + " ...) to add " + file + " to");
        }
        std::string text = NEW_COMPONENT;
        std::size_t place = text.find("ADD_NAME");
        text.replace(place, 8, "ADDED");
        place = text.find("NAME");
        // Bounded: each one found is replaced
        while (place != std::string::npos)
        {
            text.replace(place, 4, name);
            place = text.find("NAME", place + name.size());
        }
        if (!engine::writeText(path, text) || !engine::writeText(list, changed))
        {
            return Outcome::failure("couldn't write " + path);
        }
        CORE_ASSERT(std::filesystem::exists(path, error));
        return file;
    }
}
