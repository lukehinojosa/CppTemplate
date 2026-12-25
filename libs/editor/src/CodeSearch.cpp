#include <filesystem>
#include <optional>
#include <string_view>

#include <core/Assert.h>

#include "Files.h"
#include "editor/CodePlace.h"

// Finds where a component's code has to do with an event
namespace editor
{
    namespace
    {
        constexpr std::size_t MOST_FILES = 5000;

        struct CodeFile
        {
            std::string path;
            std::vector<std::string> lines;
        };

        std::vector<CodeFile> readCode(const std::vector<std::string>& folders)
        {
            std::vector<CodeFile> files;
            for (const std::string& folder : folders)
            {
                CORE_ASSERT(!folder.empty());
                std::error_code error;
                std::filesystem::recursive_directory_iterator it(folder, std::filesystem::directory_options::skip_permission_denied, error);
                // Bounded: by MOST_FILES
                while (!error && it != std::filesystem::recursive_directory_iterator() && files.size() < MOST_FILES)
                {
                    const std::string path = it->path().generic_string();
                    if (path.ends_with(".cpp") || path.ends_with(".h"))
                    {
                        CodeFile file = { .path = path, .lines = {} };
                        const std::string text = readWhole(path);
                        std::size_t start = 0;
                        // Bounded: by how much text there is
                        while (start < text.size())
                        {
                            const std::size_t end = std::min(text.find('\n', start), text.size());
                            file.lines.push_back(text.substr(start, end - start));
                            start = end + 1;
                        }
                        files.push_back(std::move(file));
                    }
                    it.increment(error);
                }
            }
            return files;
        }

        // The name after one of these words, such as Rules in "class Rules : public objects::Component"
        std::string findDeclared(std::string_view line)
        {
            for (const std::string_view word : { std::string_view("class "), std::string_view("struct ") })
            {
                const std::size_t place = line.find(word);
                if (place == std::string_view::npos || line.find(';') != std::string_view::npos || line.substr(0, place).find_first_not_of(' ') != std::string_view::npos)
                {
                    continue;
                }
                const std::string_view rest = line.substr(place + word.size());
                CORE_ASSERT(rest.size() < line.size());
                return std::string(rest.substr(0, rest.find_first_of(" :{\r")));
            }
            return {};
        }

        struct Declared
        {
            std::string name;
            CodePlace place;
        };

        // The class or struct whose TYPE that is
        std::optional<Declared> findType(const std::vector<CodeFile>& files, const std::string& type)
        {
            const std::string wanted = "TYPE = \"" + type + "\"";
            CORE_ASSERT(!type.empty());
            for (const CodeFile& file : files)
            {
                Declared last;
                for (std::size_t i = 0; i < file.lines.size(); i++)
                {
                    const std::string name = findDeclared(file.lines[i]);
                    last = name.empty() ? last : Declared{ name, { file.path, (int)i + 1, 0 } };
                    if (!last.name.empty() && file.lines[i].find(wanted) != std::string::npos)
                    {
                        CORE_ASSERT(last.place.line > 0);
                        return last;
                    }
                }
            }
            return std::nullopt;
        }
    }

    CodePlace findConnection(const std::vector<std::string>& folders, const std::string& component, const std::string& event)
    {
        const std::vector<CodeFile> files = readCode(folders);
        const std::optional<Declared> owner = findType(files, component);
        const std::optional<Declared> told = findType(files, event);
        CORE_ASSERT(!folders.empty());
        if (!owner.has_value())
        {
            return {};
        }
        const std::string wanted = "<" + (told.has_value() ? told->name : event) + ">";
        for (const CodeFile& file : files)
        {
            std::string within; // Whichever class it's in by then
            for (std::size_t i = 0; i < file.lines.size(); i++)
            {
                const std::string& line = file.lines[i];
                const std::string declared = findDeclared(line);
                const std::size_t outside = line.find("::connect(");
                const std::size_t start = outside != std::string::npos ? line.rfind(' ', outside) : std::string::npos;
                within = !declared.empty() ? declared : outside != std::string::npos ? line.substr(start == std::string::npos ? 0 : start + 1, outside - (start == std::string::npos ? 0 : start + 1)) : within;
                const std::size_t place = line.find(wanted);
                const bool isListed = place != std::string::npos && (line.substr(0, place).ends_with("on") || line.substr(0, place).ends_with("tells"));
                if (isListed && (within == owner->name || within.ends_with("::" + owner->name)))
                {
                    return { file.path, (int)i + 1, 0 };
                }
            }
        }
        CORE_ASSERT(!owner->place.path.empty());
        return owner->place;
    }
}
