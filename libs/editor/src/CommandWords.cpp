#include "editor/Commands.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <filesystem>
#include <utility>

#include <core/Assert.h>

// Making sense of what's typed on the command line
namespace editor
{
    namespace
    {
        constexpr std::string_view MARK = "--"; // In front of a value's name
        constexpr std::size_t HELP_WIDTH = 24; // Room for names in front of what they're about

        // A number, or nothing when it isn't all one
        template<typename T> core::Data readNumber(const std::string& word)
        {
            CORE_ASSERT(word.find('\0') == std::string::npos);
            T number{};
            const char* pEnd = word.data() + word.size();
            const std::from_chars_result result = std::from_chars(word.data(), pEnd, number);
            CORE_ASSERT(result.ptr <= pEnd);
            return result.ec == std::errc() && result.ptr == pEnd ? core::Data(number) : core::Data();
        }

        core::Data readFlag(const std::string& word)
        {
            constexpr std::array<const char*, 4> YES = { "yes", "true", "on", "1" };
            constexpr std::array<const char*, 4> NO = { "no", "false", "off", "0" };
            if (std::find(YES.begin(), YES.end(), word) != YES.end())
            {
                return true;
            }
            return std::find(NO.begin(), NO.end(), word) != NO.end() ? core::Data(false) : core::Data();
        }

        // Left as text when it isn't what's asked for, for run() to say so
        core::Data readValue(const std::string& word, Argument::Kind kind, const std::string& folder)
        {
            core::Data value;
            switch (kind)
            {
                case Argument::Kind::WHOLE: value = readNumber<std::int64_t>(word); break;
                case Argument::Kind::NUMBER: value = readNumber<double>(word); break;
                case Argument::Kind::FLAG: value = readFlag(word); break;
                case Argument::Kind::PATH: value = word.empty() ? word : (std::filesystem::path(folder) / word).lexically_normal().generic_string(); break;
                case Argument::Kind::PLACE:
                {
                    std::error_code error;
                    const std::filesystem::path whole = std::filesystem::path(folder) / word;
                    value = !word.empty() && std::filesystem::exists(whole, error) ? whole.lexically_normal().generic_string() : word;
                    break;
                }
                case Argument::Kind::TEXT: break;
            }
            return value.isNothing() ? core::Data(word) : value;
        }

        std::string getGroup(const std::string& name)
        {
            return name.substr(0, name.find(' '));
        }

        std::string pad(std::string text, std::size_t width)
        {
            CORE_ASSERT(width > 0);
            text.resize(std::max(text.size() + 2, width), ' ');
            return text;
        }

        core::Data listArguments(const Command& command)
        {
            constexpr std::array<const char*, 6> KINDS = { "text", "whole", "number", "flag", "path", "place" };
            core::Data list = core::Data::makeList();
            for (const Argument& argument : command.arguments)
            {
                CORE_ASSERT((std::size_t)argument.kind < KINDS.size());
                core::Data data = core::Data::makeGroup();
                data.set("name", argument.name);
                data.set("help", argument.help);
                data.set("kind", KINDS[(std::size_t)argument.kind]);
                data.set("needed", argument.isNeeded);
                for (const std::string& choice : argument.choices)
                {
                    data["choices"].add(choice);
                }
                list.add(std::move(data));
            }
            CORE_ASSERT(list.getCount() == command.arguments.size());
            return list;
        }

        // The values among the words after a command's name, and why they make no sense if they don't
        class ValueReader
        {
        public:
            ValueReader(const Command& command, const std::string& folder) : mCommand(command), mFolder(folder) {}

            std::string read(const std::vector<std::string>& words)
            {
                CORE_ASSERT(mProblem.empty());
                std::size_t i = 0;
                // Bounded: each time takes at least a word
                while (i < words.size() && mProblem.empty())
                {
                    i += words[i].starts_with(MARK) ? takeNamed(words, i) : takeNext(words[i]);
                }
                CORE_ASSERT(mGiven.isGroup());
                return mProblem;
            }
            core::Data takeGiven() { return std::move(mGiven); }

        private:
            const Argument* find(const std::string& name) const
            {
                const std::vector<Argument>& all = mCommand.arguments;
                const auto it = std::find_if(all.begin(), all.end(), [&name](const Argument& argument) { return argument.name == name; });
                return it != all.end() ? &*it : nullptr;
            }

            // How many words it took
            std::size_t takeNamed(const std::vector<std::string>& words, std::size_t place)
            {
                CORE_ASSERT(place < words.size());
                const std::string word = words[place].substr(MARK.size());
                const std::size_t equals = word.find('=');
                const std::string name = word.substr(0, equals);
                const Argument* pArgument = find(name);
                if (pArgument == nullptr)
                {
                    mProblem = "it has nothing called " + name;
                    return 1;
                }
                if (mGiven.has(name))
                {
                    mProblem = name + " is given twice. What has spaces goes in quotes";
                    return 1;
                }
                if (equals != std::string::npos)
                {
                    mGiven.set(name, readValue(word.substr(equals + 1), pArgument->kind, mFolder));
                    return 1;
                }
                const bool hasValue = place + 1 < words.size() && !words[place + 1].starts_with(MARK);
                const bool isFlag = pArgument->kind == Argument::Kind::FLAG;
                if (isFlag && (!hasValue || readFlag(words[place + 1]).isNothing()))
                {
                    mGiven.set(name, true);
                    return 1;
                }
                if (!hasValue)
                {
                    mProblem = name + " needs a value";
                    return 1;
                }
                mGiven.set(name, readValue(words[place + 1], pArgument->kind, mFolder));
                CORE_ASSERT(mGiven.has(name));
                return 2;
            }

            std::size_t takeNext(const std::string& word)
            {
                const std::vector<Argument>& all = mCommand.arguments;
                const auto it = std::find_if(all.begin(), all.end(), [this](const Argument& argument) { return !mGiven.has(argument.name); });
                if (it == all.end())
                {
                    mProblem = "it has no use for \"" + word + "\"";
                    return 1;
                }
                mGiven.set(it->name, readValue(word, it->kind, mFolder));
                CORE_ASSERT(mGiven.has(it->name));
                return 1;
            }

            const Command& mCommand;
            const std::string& mFolder;
            core::Data mGiven = core::Data::makeGroup();
            std::string mProblem;
        };
    }

    // What can be left out is in brackets
    std::string writeUse(const Command& command)
    {
        CORE_ASSERT(!command.name.empty());
        std::string text = command.name;
        for (const Argument& argument : command.arguments)
        {
            CORE_ASSERT(!argument.name.empty());
            text += argument.isNeeded ? " <" + argument.name + ">" : " [" + argument.name + "]";
        }
        return text;
    }

    std::vector<std::string> splitWords(std::string_view line)
    {
        std::vector<std::string> words;
        bool isInQuotes = false;
        bool isInWord = false;
        for (const char letter : line)
        {
            const bool isGap = !isInQuotes && (letter == ' ' || letter == '\t');
            if (!isGap && !isInWord)
            {
                words.emplace_back();
            }
            isInWord = !isGap;
            isInQuotes = letter == '"' ? !isInQuotes : isInQuotes;
            if (!isGap && letter != '"')
            {
                words.back() += letter;
            }
        }
        CORE_ASSERT(words.size() <= line.size());
        CORE_ASSERT(!isInWord || !words.empty());
        return words;
    }

    core::Result<Order> Commands::read(const std::vector<std::string>& words, const std::string& folder) const
    {
        using Outcome = core::Result<Order>;
        const bool asksFirst = !words.empty() && words.front() == "help";
        const bool asksLast = !words.empty() && words.back() == "--help";
        std::string start;
        for (std::size_t i = asksFirst ? 1 : 0; i < words.size() - (asksLast ? 1 : 0); i++)
        {
            start += start.empty() ? "" : " ";
            start += words[i];
        }
        const bool isGroup = std::any_of(mCommands.begin(), mCommands.end(), [&start](const Command& command) { return getGroup(command.name) == start; });
        if (asksFirst || asksLast || isGroup || start.empty())
        {
            Order order = explain(start);
            return order.help.empty() ? Outcome::failure(suggest({ words.begin() + (asksFirst ? 1 : 0), words.end() - (asksLast ? 1 : 0) })) : Outcome(std::move(order));
        }
        std::string name;
        for (std::size_t i = 0; i < words.size(); i++) // Until the first words are the name of one
        {
            name += name.empty() ? "" : " ";
            name += words[i];
            const Command* pCommand = find(name);
            if (pCommand == nullptr)
            {
                continue;
            }
            return readValues(*pCommand, { words.begin() + (std::ptrdiff_t)i + 1, words.end() }, folder);
        }
        CORE_ASSERT(!words.empty());
        return Outcome::failure(suggest(words));
    }

    core::Result<Order> Commands::readValues(const Command& command, const std::vector<std::string>& words, const std::string& folder)
    {
        ValueReader reader(command, folder);
        const std::string wrong = reader.read(words);
        Order order;
        order.command = command.name;
        order.given = reader.takeGiven();
        CORE_ASSERT(!order.command.empty());
        CORE_ASSERT(order.given.isGroup());
        const std::string problem = wrong.empty() ? findProblem(command, order.given) : wrong;
        return problem.empty() ? core::Result<Order>(std::move(order)) : core::Result<Order>::failure(command.name + ": " + problem + "\nUse it like this: " + writeUse(command));
    }

    Order Commands::explain(const std::string& start) const
    {
        Order order;
        order.list = core::Data::makeList();
        std::string group;
        const bool isOne = find(start) != nullptr;
        for (const Command& command : mCommands)
        {
            if (!start.empty() && command.name != start && !command.name.starts_with(start + " "))
            {
                continue;
            }
            core::Data data = core::Data::makeGroup();
            data.set("name", command.name);
            data.set("help", command.help);
            data.set("arguments", listArguments(command));
            order.list.add(std::move(data));
            if (!isOne && getGroup(command.name) != group)
            {
                group = getGroup(command.name);
                order.help += order.help.empty() ? "" : "\n";
            }
            order.help += isOne ? writeUse(command) + "\n" + command.help + "\n" : pad(writeUse(command), HELP_WIDTH * 2) + command.help + "\n";
            for (std::size_t i = 0; isOne && i < command.arguments.size(); i++)
            {
                const Argument& argument = command.arguments[i];
                const bool isPlain = argument.kind == Argument::Kind::TEXT && argument.choices.empty();
                order.help += "  " + pad(argument.name, HELP_WIDTH) + argument.help + (isPlain ? "" : " (" + describe(argument) + ")") + "\n";
            }
        }
        CORE_ASSERT(order.command.empty());
        CORE_ASSERT(order.help.empty() == (order.list.getCount() == 0));
        return order;
    }

    std::string Commands::suggest(const std::vector<std::string>& tried) const
    {
        if (!CORE_ASSERT(!tried.empty()))
        {
            return {};
        }
        const std::string& group = tried.front();
        std::vector<std::string> names;
        bool isThere = false;
        for (const Command& command : mCommands)
        {
            isThere = isThere || getGroup(command.name) == group;
        }
        for (const Command& command : mCommands)
        {
            const std::string name = isThere ? command.name.substr(std::min(command.name.size(), group.size() + 1)) : getGroup(command.name);
            if ((!isThere || getGroup(command.name) == group) && std::find(names.begin(), names.end(), name) == names.end())
            {
                names.push_back(name);
            }
        }
        const std::string wanted = tried.size() > 1 ? group + " " + tried[1] : group;
        std::string text = "there's no command called " + wanted + "; " + (isThere ? group + " has " : "they start with ");
        for (const std::string& name : names)
        {
            text += (&name == &names.front() ? "" : ", ") + name;
        }
        CORE_ASSERT(!text.empty());
        return text;
    }
}
