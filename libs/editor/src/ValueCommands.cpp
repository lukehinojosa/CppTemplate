#include <algorithm>
#include <utility>

#include <core/Assert.h>
#include <engine/Game.h>

#include "Text.h"
#include "editor/Editor.h"

// Commands for what the game publishes by name, and what of that it remembers between runs
namespace editor
{
    namespace
    {
        using Outcome = core::Result<core::Data>;
        using Kind = objects::Property::Kind;

        // What a saved value is when nothing that's open publishes it, going by what's in the file
        std::optional<Kind> guessKind(const core::Data& saved)
        {
            switch (saved.getKind())
            {
            case core::Data::Kind::FLAG:
                return Kind::FLAG;
            case core::Data::Kind::WHOLE:
            case core::Data::Kind::NUMBER:
                return Kind::NUMBER;
            case core::Data::Kind::TEXT:
                return Kind::TEXT;
            case core::Data::Kind::NOTHING:
            case core::Data::Kind::LIST:
            case core::Data::Kind::GROUP:
                break;
            }
            return std::nullopt;
        }
    }

    engine::SavedValues& Editor::getSaved()
    {
        engine::SavedValues* pPlayed = mPlayer.isPlaying() ? mPlayer.getGame().getSavedValues() : nullptr;
        CORE_ASSERT(mSaved.getAll().isGroup());
        return pPlayed != nullptr ? *pPlayed : mSaved;
    }

    void Editor::readSaved()
    {
        if (mPlayer.isPlaying())
        {
            return; // The game has them, and writes the file itself
        }
        std::string title = mPlayer.getGame().getTitle();
        if (title.empty() && mCode.isLoaded())
        {
            const engine::GameMaker makeGame = mCode.findGame();
            const std::unique_ptr<engine::Game> pGame = makeGame != nullptr ? makeGame() : nullptr; // Only for what it's called
            title = pGame != nullptr ? pGame->getConfig().title : std::string();
        }
        if (title.empty() && mpProject != nullptr)
        {
            title = mpProject->name;
        }
        mSaved.open(title);
        CORE_ASSERT(mSaved.getAll().isGroup());
    }

    objects::World* Editor::findValueWorld()
    {
        const std::vector<Edits*> all = listEdits(); // The scene's come first, and find what's Global too
        CORE_ASSERT(all.size() <= 2);
        return !all.empty() ? all.front()->getWorld() : nullptr;
    }

    std::vector<Editor::ShownValue> Editor::listNamedValues()
    {
        std::vector<ShownValue> all;
        const objects::World* pWorld = findValueWorld();
        const core::Data saved = !mPlayer.isRemote() ? getSaved().getAll() : core::Data::makeGroup(); // What it has saved is with the game
        for (objects::NamedValue& value : pWorld != nullptr ? pWorld->listValues() : std::vector<objects::NamedValue>())
        {
            const std::string name(value.property.name);
            CORE_ASSERT(!name.empty());
            all.push_back({ name, std::move(value), saved.get(name) });
        }
        const std::size_t published = all.size();
        for (std::size_t i = 0; i < saved.getCount(); i++)
        {
            const std::string& name = saved.getName(i);
            const auto isSame = [&name](const ShownValue& value) { return value.name == name; };
            if (std::none_of(all.begin(), all.begin() + (std::ptrdiff_t)published, isSame))
            {
                all.push_back({ name, std::nullopt, saved.at(i) });
            }
        }
        const auto isBefore = [](const ShownValue& a, const ShownValue& b) { return a.name < b.name; };
        std::stable_sort(all.begin(), all.end(), isBefore);
        CORE_ASSERT(all.size() >= published);
        return all;
    }

    core::Data Editor::describeValue(const ShownValue& value)
    {
        core::Data data = core::Data::makeGroup();
        data.set("name", value.name);
        data.set("value", value.published.has_value() ? value.published->property.read() : core::Data());
        data.set("full", value.published.has_value() && value.published->full > 0.0 ? core::Data(value.published->full) : core::Data());
        data.set("saved", value.saved);
        data.set("from", value.published.has_value() ? namePath(value.published->pOwner->getObject()) : std::string());
        CORE_ASSERT(!value.name.empty());
        CORE_ASSERT(value.published.has_value() || !value.saved.isNothing());
        return data;
    }

    Outcome Editor::setNamedValue(const std::string& name, const std::string& text)
    {
        const std::vector<ShownValue> all = listNamedValues();
        const auto it = std::find_if(all.begin(), all.end(), [&name](const ShownValue& value) { return value.name == name; });
        const bool isPlaying = mPlayer.isPlaying();
        const objects::NamedValue* pPublished = it != all.end() && it->published.has_value() ? &*it->published : nullptr;
        if (it == all.end() || (isPlaying && pPublished == nullptr))
        {
            return Outcome::failure("nothing publishes " + name + (isPlaying ? " now" : "") + "; \"value list\" says what there is");
        }
        const bool isKept = !it->saved.isNothing() || (pPublished != nullptr && pPublished->isSaved);
        if (!isPlaying && !isKept)
        {
            return Outcome::failure(name + " isn't one that's saved, so it starts as the scene has it");
        }
        const std::optional<Kind> kind = pPublished != nullptr ? pPublished->property.kind : guessKind(it->saved);
        if (!kind.has_value())
        {
            return Outcome::failure("nothing here publishes " + name + ", so there's no telling what it can be");
        }
        const objects::Property property = pPublished != nullptr ? pPublished->property : objects::Property{ .name = it->name, .kind = *kind };
        Outcome read = objects::readTyped(property, text, pPublished != nullptr ? pPublished->pOwner->getWorld() : mScene.getWorld());
        if (!read.isOk())
        {
            return Outcome::failure(name + " " + read.getError());
        }
        if (mPlayer.isRemote() && pPublished != nullptr)
        {
            mPlayer.getRemote().setValue(name, read.getValue());
            pPublished->property.write(read.getValue());
            return read;
        }
        if (isPlaying && pPublished != nullptr)
        {
            const bool isSet = pPublished->pOwner->getWorld().setValue(name, read.getValue());
            return isSet ? read : Outcome::failure(name + " can't be changed now, as what publishes it is off");
        }
        mSaved.set(name, read.getValue());
        CORE_ASSERT(mSaved.getAll().has(name));
        return mSaved.save() ? read : Outcome::failure("its file couldn't be written");
    }

    Outcome Editor::forgetValues(const core::Data& given)
    {
        const std::string name = given.get("name").getText();
        const bool isAll = given.get("all").getFlag();
        if (mPlayer.isPlaying())
        {
            return Outcome::failure("the game has to stop first, as it still has them and would save them again");
        }
        if (name.empty() == !isAll)
        {
            return Outcome::failure("give a name, or --all for everything that's saved");
        }
        if (!isAll && !mSaved.getAll().has(name))
        {
            return Outcome::failure("there's nothing saved by the name " + name);
        }
        const std::size_t before = mSaved.getAll().getCount();
        isAll ? mSaved.clear() : mSaved.remove(name);
        const std::size_t gone = before - mSaved.getAll().getCount();
        CORE_ASSERT(isAll || gone == 1);
        return mSaved.save() ? Outcome(core::Data("forgot " + std::to_string(gone) + (gone == 1 ? " value" : " values"))) : Outcome::failure("its file couldn't be written");
    }

    void Editor::addValueCommands()
    {
        const auto isOpen = [this]() { return mpProject != nullptr; };
        const auto list = [this](const core::Data& given) -> Outcome
        {
            readSaved();
            core::Data all = core::Data::makeList();
            for (const ShownValue& value : listNamedValues())
            {
                if (hasText(value.name, given.get("search").getText()))
                {
                    all.add(describeValue(value));
                }
            }
            return all;
        };
        const auto get = [this](const core::Data& given) -> Outcome
        {
            readSaved();
            const std::string name = given.get("name").getText();
            for (const ShownValue& value : listNamedValues())
            {
                if (value.name == name)
                {
                    const bool isFromFile = !value.published.has_value() || (value.published->isSaved && !mPlayer.isPlaying() && !value.saved.isNothing());
                    return isFromFile ? value.saved : value.published->property.read();
                }
            }
            return Outcome::failure("there's no value called " + name + "; \"value list\" says what there is");
        };
        const auto set = [this](const core::Data& given) -> Outcome
        {
            readSaved();
            return setNamedValue(given.get("name").getText(), given.get("to").getText());
        };
        const auto forget = [this](const core::Data& given) -> Outcome
        {
            readSaved();
            return forgetValues(given);
        };
        const Argument name = { "name", "what it's published by, such as health" };
        mCommands.add({ .name = "value list", .help = "Everything that's published by name, and what's saved", .run = list, .arguments = { { "search", "only those with this in their name", false } }, .canRun = isOpen });
        mCommands.add({ .name = "value get", .help = "What one is, or would start as while the game is stopped", .run = get, .arguments = { name }, .canRun = isOpen });
        mCommands.add({ .name = "value set", .help = "Changes one in the game, or what's saved while the game is stopped", .run = set, .arguments = { name, { "to", "what to" } }, .canRun = isOpen });
        mCommands.add({ .name = "value forget", .help = "Has the game start without a value it saved", .run = forget, .arguments = { { "name", "which one", false }, { "all", "whether to forget every one", false, Argument::Kind::FLAG } }, .canRun = isOpen });
        CORE_ASSERT(mCommands.find("value list") != nullptr);
        CORE_ASSERT(mCommands.find("value forget") != nullptr);
    }
}
