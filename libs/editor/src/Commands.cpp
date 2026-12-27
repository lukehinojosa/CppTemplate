#include "editor/Commands.h"

#include <algorithm>
#include <array>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        bool isKind(const core::Data& value, Argument::Kind kind)
        {
            using Kind = core::Data::Kind;
            switch (kind)
            {
                case Argument::Kind::FLAG: return value.getKind() == Kind::FLAG;
                case Argument::Kind::WHOLE: return value.getKind() == Kind::WHOLE;
                case Argument::Kind::NUMBER: return value.getKind() == Kind::WHOLE || value.getKind() == Kind::NUMBER;
                case Argument::Kind::TEXT:
                case Argument::Kind::PATH:
                case Argument::Kind::PLACE: break;
            }
            return value.getKind() == Kind::TEXT;
        }

        bool isChoice(const core::Data& value, const Argument& argument)
        {
            const std::vector<std::string>& choices = argument.choices;
            return choices.empty() || std::find(choices.begin(), choices.end(), value.getText()) != choices.end();
        }
    }

    std::string describe(const Argument& argument)
    {
        constexpr std::array<const char*, 5> KINDS = { "text", "a whole number", "a number", "yes or no", "a path" };
        CORE_ASSERT((std::size_t)argument.kind < KINDS.size());
        CORE_ASSERT(!argument.name.empty());
        if (argument.choices.empty())
        {
            return KINDS[(std::size_t)argument.kind];
        }
        std::string text = "one of: ";
        for (const std::string& choice : argument.choices)
        {
            text += (&choice == &argument.choices.front() ? "" : ", ") + choice;
        }
        return text;
    }

    std::string Commands::findProblem(const Command& command, const core::Data& given)
    {
        CORE_ASSERT(!command.name.empty());
        CORE_ASSERT(given.isGroup());
        for (const Argument& argument : command.arguments)
        {
            if (argument.isNeeded && !given.has(argument.name))
            {
                return "it needs " + argument.name + ": " + argument.help;
            }
        }
        for (std::size_t i = 0; i < given.getCount(); i++)
        {
            const std::string& name = given.getName(i);
            const bool isKnown = std::any_of(command.arguments.begin(), command.arguments.end(), [&name](const Argument& argument) { return argument.name == name; });
            if (!isKnown)
            {
                return "it has nothing called " + name;
            }
        }
        for (const Argument& argument : command.arguments)
        {
            const core::Data& value = given.get(argument.name);
            if (given.has(argument.name) && (!isKind(value, argument.kind) || !isChoice(value, argument)))
            {
                return argument.name + " has to be " + describe(argument);
            }
        }
        return {};
    }

    void Commands::add(Command command)
    {
        const bool isNamed = command.name.find(' ') != std::string::npos;
        if (!CORE_ASSERT(isNamed) || !CORE_ASSERT(command.run != nullptr) || !CORE_ASSERT(find(command.name) == nullptr))
        {
            return;
        }
        mCommands.push_back(std::move(command));
    }

    void Commands::shorten(std::size_t count)
    {
        CORE_ASSERT(count <= mCommands.size());
        mCommands.erase(mCommands.begin() + (std::ptrdiff_t)std::min(count, mCommands.size()), mCommands.end());
    }

    const Command* Commands::find(std::string_view name) const
    {
        const auto it = std::find_if(mCommands.begin(), mCommands.end(), [name](const Command& command) { return command.name == name; });
        return it != mCommands.end() ? &*it : nullptr;
    }

    core::Result<core::Data> Commands::run(std::string_view name, const core::Data& given) const
    {
        using Outcome = core::Result<core::Data>;
        const Command* pCommand = find(name);
        if (pCommand == nullptr)
        {
            return Outcome::failure("there's no command called " + std::string(name));
        }
        const std::string problem = given.isGroup() ? findProblem(*pCommand, given) : "it needs a group of values";
        if (!problem.empty())
        {
            return Outcome::failure(pCommand->name + ": " + problem);
        }
        if (!canRun(*pCommand))
        {
            return Outcome::failure(pCommand->name + " can't be used right now");
        }
        CORE_ASSERT(pCommand->run != nullptr);
        const std::function<Outcome(const core::Data&)> run = pCommand->run; // It may add others
        CORE_ASSERT(run != nullptr);
        return run(given);
    }
}
