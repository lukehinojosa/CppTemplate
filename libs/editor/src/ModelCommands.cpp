#include <algorithm>
#include <cmath>
#include <string>
#include <utility>

#include <core/Assert.h>
#include <engine/Color.h>
#include <engine/ModelChoices.h>

#include "editor/Editor.h"

// Commands for how a model's surfaces look, and for what it does
namespace editor
{
    using engine::FileChoices;
    using engine::MoveChoices;
    using engine::SurfaceChoices;

    namespace
    {
        using Outcome = core::Result<core::Data>;
        using Changed = core::Result<bool>;

        constexpr const char* LATER = "later"; // What's asked of a model that's still being read

        const Argument PATH = { "path", "of a model in the project, such as assets/hero.glb" };
        const Argument MOVING = { "path", "of a model or a drawing in the project, such as assets/hero.aseprite" };

        double round(float number)
        {
            return std::round((double)number * 1000.0) / 1000.0;
        }

        template <typename T>
        std::string listNames(const std::vector<T>& all)
        {
            std::string names;
            for (const T& one : all)
            {
                names.append(names.empty() ? "" : ", ").append(one.name);
            }
            return names.empty() ? "none" : names;
        }

        core::Data describe(const engine::SurfaceLook& look, const SurfaceChoices* pChosen)
        {
            const SurfaceChoices chosen = pChosen != nullptr ? *pChosen : SurfaceChoices{ .name = look.name };
            core::Data data = core::Data::makeGroup();
            CORE_ASSERT(!look.name.empty());
            data.set("name", look.name);
            data.set("color", engine::writeColor(chosen.color.value_or(look.color)));
            data.set("picture", chosen.picture.value_or(look.hasPicture ? "own" : "none"));
            data.set("bumps", chosen.bumps.value_or(look.hasBumps ? "own" : "none"));
            data.set("rough", round(chosen.roughness.value_or(look.surface.roughness)));
            data.set("metal", round(chosen.metalness.value_or(look.surface.metalness)));
            data.set("glow", engine::writeColor(chosen.glow.value_or(look.surface.glow)));
            data.set("glow-strength", round(chosen.glowStrength.value_or(look.surface.glowStrength)));
            data.set("holes", chosen.hasHoles.value_or(look.surface.cutout > 0.0f));
            data.set("crisp", chosen.isCrisp.value_or(look.isCrisp));
            data.set("changed", !chosen.isUsual());
            CORE_ASSERT(data.has("changed"));
            return data;
        }

        core::Data describe(const FileFacts::Move& move, const FileFacts::Move& own, bool isChanged)
        {
            core::Data data = core::Data::makeGroup();
            CORE_ASSERT(!move.from.empty());
            data.set("name", move.name);
            data.set("from", move.from);
            data.set("seconds", round(move.seconds));
            data.set("speed", move.seconds > 0.0f ? round(own.seconds / move.seconds) : 1.0);
            data.set("round", move.goesRound);
            data.set("marks", engine::writeMarks(own.marks));
            if (!move.source.empty())
            {
                data.set("file", move.source);
            }
            data.set("changed", isChanged);
            CORE_ASSERT(data.has("round"));
            return data;
        }

        // A picture of the project's, "none", or "own" for the file's
        core::Result<std::optional<std::string>> readPicture(const ProjectFiles& files, const std::string& text)
        {
            using Read = core::Result<std::optional<std::string>>;
            if (text == "own" || text == "none")
            {
                return Read(text == "own" ? std::optional<std::string>() : std::optional<std::string>(std::string()));
            }
            const std::string path = ProjectFiles::tidy(text);
            CORE_ASSERT(path.empty() || path.back() != '/');
            const bool isPicture = files.find(path) != nullptr && FileFacts::findSort(path) == FileFacts::Sort::PICTURE;
            return isPicture ? Read(path) : Read::failure(files.find(path) == nullptr ? "there's no picture at " + text + "; it can also be own or none" : text + " isn't a picture");
        }

        Changed change(const ProjectFiles& files, const core::Data& given, SurfaceChoices& chosen)
        {
            chosen = given.get("usual").getFlag() ? SurfaceChoices{ .name = chosen.name } : chosen;
            for (const bool isGlow : { false, true })
            {
                const char* pName = isGlow ? "glow" : "color";
                const std::optional<engine::Color> color = given.has(pName) ? engine::parseColor(given.get(pName).getText()) : std::nullopt;
                if (given.has(pName) && !color.has_value())
                {
                    return Changed::failure("a colour is written like #ff8800, and not \"" + given.get(pName).getText() + "\"");
                }
                std::optional<engine::Color>& kept = isGlow ? chosen.glow : chosen.color;
                kept = color.has_value() ? color : kept;
            }
            for (const bool isBumps : { false, true })
            {
                const char* pName = isBumps ? "bumps" : "picture";
                std::optional<std::string>& kept = isBumps ? chosen.bumps : chosen.picture;
                const core::Result<std::optional<std::string>> picture = given.has(pName) ? readPicture(files, given.get(pName).getText()) : core::Result<std::optional<std::string>>(kept);
                if (!picture.isOk())
                {
                    return Changed::failure(picture.getError());
                }
                kept = picture.getValue();
            }
            const auto take = [&given](const char* pName, float most, std::optional<float>& kept)
            {
                kept = given.has(pName) ? std::optional<float>(std::clamp((float)given.get(pName).getNumber(), 0.0f, most)) : kept;
            };
            take("rough", 1.0f, chosen.roughness);
            take("metal", 1.0f, chosen.metalness);
            take("glow-strength", 100.0f, chosen.glowStrength);
            chosen.hasHoles = given.has("holes") ? std::optional<bool>(given.get("holes").getFlag()) : chosen.hasHoles;
            chosen.isCrisp = given.has("crisp") ? std::optional<bool>(given.get("crisp").getFlag()) : chosen.isCrisp;
            CORE_ASSERT(!chosen.name.empty());
            CORE_ASSERT(!chosen.roughness.has_value() || *chosen.roughness >= 0.0f);
            return true;
        }

        Changed change(const core::Data& given, MoveChoices& chosen)
        {
            CORE_ASSERT(given.isGroup());
            chosen = given.get("usual").getFlag() ? MoveChoices{ .from = chosen.from } : chosen;
            CORE_ASSERT(!chosen.from.empty());
            chosen.name = given.has("name") ? given.get("name").getText() : chosen.name;
            chosen.goesRound = given.has("round") ? std::optional<bool>(given.get("round").getFlag()) : chosen.goesRound;
            const float speed = (float)given.get("speed").getNumber((double)chosen.speed);
            if (speed <= 0.0f)
            {
                return Changed::failure("the speed has to be more than nothing; 2 is twice as fast as in the file");
            }
            chosen.speed = std::clamp(speed, 0.01f, 100.0f);
            if (given.has("marks"))
            {
                chosen.marks = engine::parseMarks(given.get("marks").getText());
                if (!chosen.marks.has_value())
                {
                    return Changed::failure("marks are names with the seconds they're at in the file, like \"footstep 0.2, footstep 0.7\"");
                }
            }
            CORE_ASSERT(chosen.speed > 0.0f);
            return true;
        }
    }

    core::Result<std::string> Editor::findModel(const core::Data& given, bool isMove)
    {
        using Found = core::Result<std::string>;
        const std::string path = ProjectFiles::tidy(given.get("path").getText());
        const ProjectFiles::Entry* pEntry = mFiles.find(path);
        const FileFacts::Sort sort = pEntry != nullptr && !pEntry->isFolder ? FileFacts::findSort(path) : FileFacts::Sort::OTHER;
        if (sort != FileFacts::Sort::MODEL && (sort != FileFacts::Sort::PICTURE || !isMove))
        {
            return Found::failure(pEntry == nullptr ? "there's no file at " + given.get("path").getText() + "; \"asset list --kind model\" lists them" : path + (isMove ? " isn't a model or a picture" : " isn't a model"));
        }
        const FileFacts* pFacts = mImporter.findFacts(path);
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(pFacts == nullptr || pFacts->sort == sort);
        const std::string problem = mImporter.findProblem(path);
        return pFacts != nullptr ? Found(path) : Found::failure(problem.empty() ? path + " can't be read" : problem);
    }

    core::Result<core::Data> Editor::startAbout(const core::Data& given, bool isMove)
    {
        const std::string path = ProjectFiles::tidy(given.get("path").getText());
        const ProjectFiles::Entry* pEntry = mFiles.find(path);
        const FileFacts::Sort sort = pEntry != nullptr && !pEntry->isFolder ? FileFacts::findSort(path) : FileFacts::Sort::OTHER;
        const bool isModel = sort == FileFacts::Sort::MODEL;
        CORE_ASSERT(given.isGroup());
        if (isModel && isMove && (given.has("from") || given.has("without")))
        {
            return chooseLender(path, given.get("from").getText(), given.get("without").getText());
        }
        if (!(isModel || (sort == FileFacts::Sort::PICTURE && isMove)) || mImporter.isKnown(path))
        {
            return isMove ? chooseMove(given) : chooseSurface(given);
        }
        core::Data later = core::Data::makeGroup();
        later.set(LATER, given);
        CORE_ASSERT(later.has(LATER));
        return later;
    }

    std::optional<core::Result<core::Data>> Editor::finishAbout(const core::Data& started, bool isMove)
    {
        if (!started.isGroup() || !started.has(LATER))
        {
            return Outcome(started);
        }
        const Outcome now = startAbout(started.get(LATER), isMove);
        CORE_ASSERT(now.isOk() || !now.getError().empty());
        const bool isLater = now.isOk() && now.getValue().isGroup() && now.getValue().has(LATER);
        CORE_ASSERT(mpProject != nullptr);
        return isLater ? std::nullopt : std::optional<Outcome>(now);
    }

    core::Result<core::Data> Editor::chooseSurface(const core::Data& given)
    {
        const core::Result<std::string> path = findModel(given, false);
        if (!path.isOk())
        {
            return Outcome::failure(path.getError());
        }
        const std::vector<engine::SurfaceLook> looks = mImporter.findFacts(path.getValue())->surfaces;
        FileChoices choices = mImporter.getChoices(path.getValue());
        const std::string name = given.get("surface").getText();
        if (name.empty())
        {
            core::Data list = core::Data::makeList();
            std::for_each(looks.begin(), looks.end(), [&list, &choices](const engine::SurfaceLook& look) { list.add(describe(look, choices.findSurface(look.name))); });
            return given.getCount() > 1 ? Outcome::failure("which surface? There's " + listNames(looks)) : Outcome(std::move(list));
        }
        const auto it = std::find_if(looks.begin(), looks.end(), [&name](const engine::SurfaceLook& look) { return look.name == name; });
        if (it == looks.end())
        {
            return Outcome::failure("it has no surface called \"" + name + "\"; there's " + listNames(looks));
        }
        if (given.getCount() > 2)
        {
            const Changed changed = change(mFiles, given, choices.changeSurface(name));
            const Changed chosen = changed.isOk() ? mImporter.choose(path.getValue(), choices) : changed;
            CORE_ASSERT(chosen.isOk() || !chosen.getError().empty());
            if (!chosen.isOk())
            {
                return Outcome::failure(chosen.getError());
            }
        }
        CORE_ASSERT(it->name == name);
        return describe(*it, choices.findSurface(name));
    }

    core::Result<core::Data> Editor::chooseLender(const std::string& path, const std::string& from, const std::string& without)
    {
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(!from.empty() || !without.empty());
        core::Data asked = core::Data::makeGroup(); // To list all that it does, once that's known
        asked.set("path", path);
        core::Data list = core::Data::makeGroup();
        list.set(LATER, std::move(asked));
        if (!from.empty())
        {
            const Changed given = mImporter.giveMoves(ProjectFiles::tidy(from), path);
            return given.isOk() ? Outcome(list) : Outcome::failure(given.getError());
        }
        FileChoices choices = mImporter.getChoices(path);
        if (std::erase(choices.movesFrom, ProjectFiles::tidy(without)) == 0)
        {
            return Outcome::failure("it has no moves from " + without);
        }
        const Changed chosen = mImporter.choose(path, choices);
        return chosen.isOk() ? Outcome(list) : Outcome::failure(chosen.getError());
    }

    core::Result<core::Data> Editor::chooseMove(const core::Data& given)
    {
        const core::Result<std::string> path = findModel(given, true);
        if (!path.isOk())
        {
            return Outcome::failure(path.getError());
        }
        const FileFacts facts = *mImporter.findFacts(path.getValue());
        if (facts.moves.empty() && given.getCount() > 1)
        {
            return Outcome::failure(path.getValue() + " doesn't move; \"asset choose\" can cut a picture into frames");
        }
        FileChoices choices = mImporter.getChoices(path.getValue());
        std::vector<FileFacts::Move> moves = facts.listMoves(choices);
        const std::string name = given.get("move").getText();
        const auto tell = [&facts, &choices](std::size_t at)
        {
            const MoveChoices* pChosen = choices.findMove(facts.moves[at].from);
            return describe(facts.listMoves(choices)[at], { .seconds = facts.moves[at].seconds, .marks = pChosen != nullptr && pChosen->marks.has_value() ? *pChosen->marks : facts.moves[at].marks }, pChosen != nullptr && !pChosen->isUsual());
        };
        if (name.empty())
        {
            core::Data list = core::Data::makeList();
            for (std::size_t i = 0; i < moves.size(); i++)
            {
                list.add(tell(i));
            }
            return given.getCount() > 1 ? Outcome::failure("which one? There's " + listNames(moves)) : Outcome(std::move(list));
        }
        auto it = std::find_if(moves.begin(), moves.end(), [&name](const FileFacts::Move& move) { return move.name == name; });
        it = it != moves.end() ? it : std::find_if(moves.begin(), moves.end(), [&name](const FileFacts::Move& move) { return move.from == name; });
        if (it == moves.end())
        {
            return Outcome::failure("it has no animation called \"" + name + "\"; there's " + listNames(moves));
        }
        const Changed changed = given.getCount() > 2 ? change(given, choices.changeMove(it->from)) : Changed(true);
        const Changed chosen = changed.isOk() && given.getCount() > 2 ? mImporter.choose(path.getValue(), choices) : changed;
        CORE_ASSERT(chosen.isOk() || !chosen.getError().empty());
        return chosen.isOk() ? Outcome(tell((std::size_t)(it - moves.begin()))) : Outcome::failure(chosen.getError());
    }

    void Editor::addModelCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        mCommands.add({ .name = "asset surface",
                        .help = "Tells how a model's surfaces look, or changes one of them, everywhere that it's used",
                        .run = [this](const core::Data& given) { return startAbout(given, false); },
                        .arguments = { PATH,
                                       { "surface", "one of them, or all to look at unless given", false },
                                       { "color", "such as #ff8800, over its picture when it has one", false },
                                       { "picture", "one of the project's, or none, or own for that in the file", false },
                                       { "bumps", "the same for its bump map, also called a normal map", false },
                                       { "rough", "from 0, a mirror, to 1, chalk", false, Argument::Kind::NUMBER },
                                       { "metal", "0 for nearly everything, and 1 for bare metal", false, Argument::Kind::NUMBER },
                                       { "glow", "the colour of its own light", false },
                                       { "glow-strength", "how bright that is; above 1 it dazzles", false, Argument::Kind::NUMBER },
                                       { "holes", "whether there's nothing where its picture can be seen through", false, Argument::Kind::FLAG },
                                       { "crisp", "whether its picture is pixel art", false, Argument::Kind::FLAG },
                                       { "usual", "whether to have it as in the file first", false, Argument::Kind::FLAG } },
                        .finish = [this](const core::Data& started) { return finishAbout(started, false); },
                        .canRun = hasProject });
        mCommands.add({ .name = "asset animation",
                        .help = "Tells what a model or a drawing can do, or changes one of its animations, or has a model do what another does",
                        .run = [this](const core::Data& given) { return startAbout(given, true); },
                        .arguments = { MOVING,
                                       { "move", "one of them, or all to look at unless given", false },
                                       { "name", "what to call it, such as walk", false },
                                       { "speed", "2 is twice as fast as in the file", false, Argument::Kind::NUMBER },
                                       { "round", "whether it's done over and over", false, Argument::Kind::FLAG },
                                       { "marks", "moments to tell of, at their seconds in the file, such as \"footstep 0.2, footstep 0.7\"", false },
                                       { "usual", "whether to have it as in the file first", false, Argument::Kind::FLAG },
                                       { "from", "another model whose animations it does as well", false },
                                       { "without", "one that it no longer has them from", false } },
                        .finish = [this](const core::Data& started) { return finishAbout(started, true); },
                        .canRun = hasProject });
        CORE_ASSERT(mCommands.find("asset surface") != nullptr);
        CORE_ASSERT(mCommands.find("asset animation") != nullptr);
    }
}
