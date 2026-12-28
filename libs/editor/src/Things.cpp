#include "editor/Things.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <filesystem>

#include <core/Assert.h>
#include <engine/Bindings.h>
#include <objects/Actions.h>
#include <objects/Body.h>
#include <objects/Character.h>
#include <objects/Checkpoint.h>
#include <objects/Effect.h>
#include <objects/Goal.h>
#include <objects/HandChange.h>
#include <objects/Health.h>
#include <objects/Pickup.h>
#include <objects/Link.h>
#include <objects/Model.h>
#include <objects/MoveNames.h>
#include <objects/Shape.h>
#include <objects/Sound.h>
#include <objects/Sprite.h>
#include <objects/StandIn.h>
#include <objects/UsualEvents.h>
#include <objects/Walker.h>
#include <objects/World.h>

#include "Text.h"
#include "editor/FileGuess.h"
#include "editor/Importer.h"

namespace editor
{
    using objects::Component;
    using objects::GameObject;
    using objects::World;

    namespace
    {
        constexpr std::array<RoleLabel, 4> ROLES = { {
            { Role::ART, "art", "Art", "Drawings, models, and how they move" },
            { Role::SOUND, "sound", "Sound", "What the game sounds like, and when" },
            { Role::DESIGN, "design", "Design", "Levels, and what everything in them does" },
            { Role::CODE, "code", "Code", "What it all runs on, with every window at hand" },
        } };
        constexpr std::array<PartLabel, PART_COUNT> PARTS = { {
            { Part::LOOKS, Role::ART, "looks", "look", "Looks", "A drawing, a picture or a model", "Nothing to see yet" },
            { Part::MOVES, Role::ART, "moves", "move", "Moves", "What it can be seen doing, such as walking", "It stays as it is" },
            { Part::SOUNDS, Role::SOUND, "sounds", "sound", "Sounds", "What it's heard doing", "It's silent" },
            { Part::BODY, std::nullopt, "body", "solid", "Body", "What there is to bump into. It's worked out from how it looks.", "Others go right through it" },
            { Part::BEHAVIOURS, Role::DESIGN, "behaviours", "behaviour", "Behaviours", "What it does by itself", "It does nothing by itself" },
            { Part::CONTROLS, Role::DESIGN, "controls", "control", "Controls", "What the player can have it do", "The player doesn't move it" },
            { Part::EFFECTS, Role::ART, "effects", "effect", "Effects", "Dust, smoke, sparks and lights", "Without any" },
            { Part::EVENTS, Role::CODE, "events", "event", "Events", "What others hear of from it, and what's done about it", "Nothing is done about any" },
        } };

        // Those that aren't behaviours, whatever else they do
        struct Sorted
        {
            std::string_view type;
            Part part;
        };
        constexpr std::array<Sorted, 23> SORTED = { {
            { "Model", Part::LOOKS },
            { "Sprite", Part::LOOKS },
            { "Shape", Part::LOOKS },
            { "Sky", Part::LOOKS },
            { "Wind", Part::LOOKS },
            { "Canvas", Part::LOOKS },
            { "Panel", Part::LOOKS },
            { "Text", Part::LOOKS },
            { "Picture", Part::LOOKS },
            { "Bar", Part::LOOKS },
            { "Space", Part::LOOKS },
            { "Button", Part::LOOKS },
            { "Switch", Part::LOOKS },
            { "Slider", Part::LOOKS },
            { "Picker", Part::LOOKS },
            { "TextBox", Part::LOOKS },
            { "Sound", Part::SOUNDS },
            { "Music", Part::SOUNDS },
            { "Body", Part::BODY },
            { "Character", Part::BODY },
            { "Effect", Part::EFFECTS },
            { "Light", Part::EFFECTS },
            { "Link", Part::EVENTS },
        } };

        [[nodiscard]] bool isSame(std::string_view one, std::string_view other)
        {
            const auto isLetter = [](char a, char b) { return std::tolower((unsigned char)a) == std::tolower((unsigned char)b); };
            return !one.empty() && std::equal(one.begin(), one.end(), other.begin(), other.end(), isLetter);
        }

        std::string getStem(const std::string& path)
        {
            return std::filesystem::path(path).stem().string();
        }

        std::string writeNumber(float number, const char* pFormat = "%.1f")
        {
            std::array<char, 32> text{};
            CORE_ASSERT(pFormat != nullptr);
            (void)std::snprintf(text.data(), text.size(), pFormat, (double)number); // NOLINT(cppcoreguidelines-pro-type-vararg)
            std::string written = text.data();
            const bool isWhole = written.ends_with(".0");
            CORE_ASSERT(!written.empty());
            return isWhole ? written.substr(0, written.size() - 2) : written;
        }

        // Some keys have words already, such as "Left Shift"
        std::string labelKey(const std::string& key)
        {
            CORE_ASSERT(key.size() < 1000);
            return key.find(' ') != std::string::npos ? key : makeLabel(key);
        }

        std::string describeBody(Component& component)
        {
            if (const objects::Character* pCharacter = component.as<objects::Character>())
            {
                return "Stands " + writeNumber(pCharacter->height, "%.2f") + " m tall and bumps into things";
            }
            const objects::Body* pBody = component.as<objects::Body>();
            CORE_ASSERT(pBody != nullptr);
            const FileLabel* pLabel = findLabel(getFileBodies(), pBody->kind == objects::Body::Kind::MOVES ? "moves" : "still");
            return pBody->isTrigger ? "Notices who comes and goes" : pBody->kind == objects::Body::Kind::CARRIED ? "Solid, and takes along what's on it" : pLabel->pLabel;
        }

        // Its first few numbers, such as "Speed 3 m/s"
        std::string describeValues(Component& component)
        {
            constexpr int MOST = 2;
            objects::Properties values;
            component.visit(values);
            std::string text;
            int count = 0;
            for (const objects::Property& property : values.getAll())
            {
                const bool isNumber = property.kind == objects::Property::Kind::NUMBER || property.kind == objects::Property::Kind::WHOLE;
                if (!isNumber || property.isList || !property.hints.isUsed || count == MOST)
                {
                    continue;
                }
                text.append(text.empty() ? "" : ", ").append(makeLabel(property.name)).append(" ").append(writeNumber((float)property.read().getNumber(), "%.4g"));
                text.append(property.hints.unit.empty() ? "" : " ").append(property.hints.unit);
                count++;
            }
            CORE_ASSERT(count <= MOST);
            return text;
        }

        core::Data readValues(Component& component)
        {
            const objects::Properties values = objects::listValues(component);
            core::Data all = core::Data::makeGroup();
            std::for_each(values.getAll().begin(), values.getAll().end(), [&all](const objects::Property& property) { property.name != "on" ? all.set(property.name, property.read()) : void(); });
            CORE_ASSERT(all.isGroup());
            return all;
        }

        // What's on one object, with each line's names filled in
        class Lister
        {
        public:
            Lister(const World& world, const ThingHelp& help) : mpWorld(&world), mpHelp(&help) { CORE_ASSERT(!world.getRoots().empty()); }

            std::vector<ThingLine> list(bool& isWhole)
            {
                const std::vector<GameObject*> all = mpWorld->list();
                for (GameObject* pObject : all)
                {
                    std::vector<std::string_view> before;
                    for (const std::unique_ptr<Component>& pComponent : pObject->getComponents())
                    {
                        const std::string_view type = pComponent->getType();
                        const std::ptrdiff_t same = std::count(before.begin(), before.end(), type);
                        before.push_back(type);
                        addComponent(*pObject, *pComponent, std::string(type) + (same > 0 ? ":" + std::to_string(same + 1) : ""));
                    }
                    addTold(*pObject);
                }
                addShapes();
                addMoves(isWhole);
                std::stable_sort(mLines.begin(), mLines.end(), [](const ThingLine& one, const ThingLine& other) { return one.part < other.part; });
                CORE_ASSERT(!all.empty());
                return std::move(mLines);
            }

        private:
            [[nodiscard]] bool isRoot(const GameObject& object) const { return mpWorld->getRoots().front() == &object; }

            void add(const GameObject& object, const Component& component, const std::string& address, ThingLine line)
            {
                line.object = object.getId();
                line.component = component.getId();
                line.address = address;
                line.inside = isRoot(object) ? std::string() : object.getName();
                CORE_ASSERT(!line.name.empty());
                mLines.push_back(std::move(line));
            }

            void addComponent(const GameObject& object, Component& component, const std::string& address)
            {
                const std::string_view type = component.getType();
                const auto sorted = std::find_if(SORTED.begin(), SORTED.end(), [type](const Sorted& each) { return each.type == type; });
                const Part part = sorted != SORTED.end() ? sorted->part : Part::BEHAVIOURS;
                CORE_ASSERT(!type.empty());
                if (part == Part::LOOKS)
                {
                    addLook(object, component, address);
                }
                else if (part == Part::SOUNDS || part == Part::EFFECTS)
                {
                    addHeard(object, component, address);
                }
                else if (part == Part::BODY)
                {
                    add(object, component, address, { .part = part, .name = describeBody(component) });
                }
                else if (const objects::Link* pLink = component.as<objects::Link>())
                {
                    const GameObject* pTarget = pLink->findTarget();
                    const std::string to = pTarget != nullptr && pTarget != &object ? pTarget->getName() + ": " : std::string();
                    add(object, component, address, { .part = part, .name = pLink->event.empty() ? "An event" : makeLabel(pLink->event), .about = to + labelAction(pLink->does) });
                }
                else if (objects::Walker* pWalker = component.as<objects::Walker>())
                {
                    addWalker(object, *pWalker, address);
                }
                else if (type != objects::StandIn::TYPE)
                {
                    add(object, component, address, { .part = part, .name = makeLabel(type), .about = describeValues(component), .values = readValues(component) });
                }
            }

            void addLook(const GameObject& object, Component& component, const std::string& address)
            {
                const objects::Model* pModel = component.as<objects::Model>();
                const objects::Sprite* pSprite = component.as<objects::Sprite>();
                const std::string file = pModel != nullptr ? pModel->file : pSprite != nullptr ? pSprite->file : std::string();
                if (component.as<objects::Shape>() != nullptr)
                {
                    mShapes.push_back({ &object, &component, address });
                    return;
                }
                CORE_ASSERT(!address.empty());
                add(object, component, address, { .part = Part::LOOKS, .name = file.empty() ? makeLabel(component.getType()) : std::filesystem::path(file).filename().string(), .file = file });
                const bool isKnown = std::find(mLooks.begin(), mLooks.end(), file) != mLooks.end();
                file.empty() || isKnown ? void() : mLooks.push_back(file);
            }

            void addHeard(const GameObject& object, Component& component, const std::string& address)
            {
                if (const objects::Sound* pSound = component.as<objects::Sound>())
                {
                    const bool isFile = pSound->file.find('.') != std::string::npos;
                    const std::string when = !pSound->when.empty() ? pSound->when : !pSound->playsAtStart ? WHEN_TOLD : pSound->loops ? ALWAYS : AT_START;
                    add(object, component, address, { .part = Part::SOUNDS, .name = pSound->file.empty() ? "No sound yet" : isFile ? getStem(pSound->file) : pSound->file, .about = describeWhen(when), .file = isFile ? pSound->file : std::string(), .when = when });
                    return;
                }
                const objects::Effect* pEffect = component.as<objects::Effect>();
                const std::string file = pEffect != nullptr && engine::EffectDesign::isOne(pEffect->effect) ? pEffect->effect : std::string();
                const std::string name = pEffect == nullptr ? "Light" : !file.empty() ? getStem(file) : startLarge(pEffect->effect.empty() ? "effect" : pEffect->effect);
                const std::string when = pEffect == nullptr ? std::string() : !pEffect->when.empty() ? pEffect->when : pEffect->playsAtStart ? ALWAYS : WHEN_TOLD;
                add(object, component, address, { .part = Part::EFFECTS, .name = name, .about = when.empty() ? "" : describeWhen(when), .file = file, .when = when });
                CORE_ASSERT(!mLines.empty());
            }

            void addWalker(const GameObject& object, objects::Walker& walker, const std::string& address)
            {
                const objects::Character* pCharacter = object.get<objects::Character>();
                const bool isAbove = pCharacter != nullptr && pCharacter->seenFrom == objects::SeenFrom::ABOVE;
                add(object, walker, address, { .part = Part::BEHAVIOURS, .name = isAbove ? "Walks and runs" : "Walks, runs and jumps", .about = writeNumber(walker.walkSpeed) + " m a second", .values = readValues(walker) });
                if (!walker.isListening)
                {
                    return;
                }
                const bool isAcross = pCharacter != nullptr && pCharacter->seenFrom == objects::SeenFrom::SIDE;
                add(object, walker, address, { .part = Part::CONTROLS, .name = "Move", .about = isAcross ? "A D or arrows, left stick" : "W A S D or arrows, left stick" });
                const engine::Bindings* pControls = mpHelp->pControls;
                const std::vector<std::string> known = pControls != nullptr ? pControls->getActions() : std::vector<std::string>();
                for (const std::string& action : { std::string("jump"), std::string("run") })
                {
                    if (isAbove && action == "jump")
                    {
                        continue;
                    }
                    const bool isKnown = std::find(known.begin(), known.end(), action) != known.end();
                    const std::string key = isKnown ? pControls->getKeyLabel(action) : action == "jump" ? "Space" : "LeftShift";
                    const std::string pad = isKnown ? pControls->getPadLabel(action, engine::PadBrand::XBOX) : action == "jump" ? "A" : "LeftStick";
                    add(object, walker, address, { .part = Part::CONTROLS, .name = startLarge(action), .about = labelKey(key) + (key.empty() || pad.empty() ? "" : ", ") + labelKey(pad) });
                }
                CORE_ASSERT(!mLines.empty());
            }

            // Events that only this game has
            void addTold(const GameObject& object)
            {
                for (const objects::Connection& told : objects::listTold(object))
                {
                    if (!objects::isUsualEvent(told.name))
                    {
                        mLines.push_back({ .part = Part::EVENTS, .name = makeLabel(told.name), .about = told.help.empty() ? std::string("Others can hear of it") : std::string(told.help), .object = object.getId(), .inside = isRoot(object) ? std::string() : object.getName() });
                    }
                }
                CORE_ASSERT(!object.getId().isNone());
            }

            // All of them are one look
            void addShapes()
            {
                if (mShapes.empty())
                {
                    return;
                }
                const Shape& first = mShapes.front();
                bool isStandIn = false;
                for (const GameObject* pObject : mpWorld->list())
                {
                    const objects::StandIn* pStandIn = pObject->get<objects::StandIn>();
                    isStandIn = isStandIn || (pStandIn != nullptr && pStandIn->role == objects::StandIn::Role::LOOKS);
                }
                const std::string count = mShapes.size() == 1 ? "A simple shape" : std::to_string(mShapes.size()) + " simple shapes";
                CORE_ASSERT(first.pComponent != nullptr);
                add(*first.pObject, *first.pComponent, first.address, { .part = Part::LOOKS, .name = isStandIn ? "Stand-in" : count, .about = isStandIn ? "Until there's a drawing or a model" : "", .isStandIn = isStandIn });
            }

            void addMoves(bool& isWhole)
            {
                std::vector<std::string> names;
                std::string from;
                CORE_ASSERT(mpWorld != nullptr);
                for (const std::string& file : mLooks)
                {
                    const FileFacts* pFacts = mpHelp->pImporter != nullptr ? mpHelp->pImporter->findFacts(file) : nullptr;
                    isWhole = isWhole && (mpHelp->pImporter == nullptr || mpHelp->pImporter->isKnown(file));
                    for (const FileFacts::Move& move : pFacts != nullptr ? pFacts->listMoves(mpHelp->pImporter->getChoices(file)) : std::vector<FileFacts::Move>())
                    {
                        names.push_back(move.name);
                        from = from.empty() ? file : from;
                    }
                }
                const std::vector<GameObject*> all = mpWorld->list();
                const auto walker = std::find_if(all.begin(), all.end(), [](const GameObject* pObject) { return pObject->get<objects::Character>() != nullptr; });
                addMoveLines(mLines, names, from);
                if (walker != all.end() && isWhole)
                {
                    addStoodIn(mLines, names, (*walker)->get<objects::Character>()->seenFrom == objects::SeenFrom::ABOVE);
                }
            }

        public:
            static void addMoveLines(std::vector<ThingLine>& lines, const std::vector<std::string>& names, const std::string& from)
            {
                std::string text;
                for (const std::string& name : names)
                {
                    text += (text.empty() ? "" : ", ") + startLarge(name);
                }
                CORE_ASSERT(names.empty() || !from.empty());
                if (!names.empty())
                {
                    lines.push_back({ .part = Part::MOVES, .name = text, .about = "From " + std::filesystem::path(from).filename().string(), .file = from });
                }
            }

            // What somebody who walks about does without a move of their own for it
            static void addStoodIn(std::vector<ThingLine>& lines, const std::vector<std::string>& names, bool isAbove)
            {
                CORE_ASSERT(!objects::getUsualMoves().empty());
                for (const std::string_view usual : objects::getUsualMoves())
                {
                    const objects::MoveChoice choice = objects::chooseMove(names, usual);
                    const bool isLeftOut = isAbove && (usual == "jump" || usual == "fall");
                    if (!choice.isOwn && !isLeftOut)
                    {
                        lines.push_back({ .part = Part::MOVES, .name = startLarge(std::string(usual)), .about = objects::describeMove(names, usual), .isStandIn = choice.name.empty() });
                    }
                }
                CORE_ASSERT(lines.size() < 10000);
            }

        private:
            struct Shape
            {
                const GameObject* pObject = nullptr;
                const Component* pComponent = nullptr;
                std::string address;
            };

            const World* mpWorld;
            const ThingHelp* mpHelp;
            std::vector<ThingLine> mLines;
            std::vector<Shape> mShapes;
            std::vector<std::string> mLooks; // The files that it's seen as
        };
    }

    std::span<const RoleLabel> getRoles()
    {
        return ROLES;
    }

    const RoleLabel& getLabel(Role role)
    {
        CORE_ASSERT(ROLES[(std::size_t)role].role == role);
        return ROLES[(std::size_t)role];
    }

    std::optional<Role> findRole(std::string_view name)
    {
        const auto it = std::find_if(ROLES.begin(), ROLES.end(), [name](const RoleLabel& label) { return isSame(label.name, name); });
        CORE_ASSERT(it == ROLES.end() || !it->name.empty());
        return it != ROLES.end() ? std::optional(it->role) : std::nullopt;
    }

    std::span<const PartLabel> getParts()
    {
        return PARTS;
    }

    const PartLabel& getLabel(Part part)
    {
        CORE_ASSERT(PARTS[(std::size_t)part].part == part);
        return PARTS[(std::size_t)part];
    }

    std::optional<Part> findPart(std::string_view name)
    {
        const auto it = std::find_if(PARTS.begin(), PARTS.end(), [name](const PartLabel& label) { return isSame(label.name, name) || isSame(label.one, name); });
        CORE_ASSERT(it == PARTS.end() || !it->name.empty());
        return it != PARTS.end() ? std::optional(it->part) : std::nullopt;
    }

    bool Category::wants(Part part) const
    {
        CORE_ASSERT((std::size_t)part < PART_COUNT);
        return std::find(parts.begin(), parts.end(), part) != parts.end();
    }

    core::Data Category::write() const
    {
        core::Data data = core::Data::makeGroup();
        core::Data list = core::Data::makeList();
        std::for_each(parts.begin(), parts.end(), [&list](Part part) { list.add(std::string(getLabel(part).name)); });
        CORE_ASSERT(!name.empty());
        data.set("name", name);
        data.set("label", label);
        data.set("help", help);
        data.set("parts", std::move(list));
        return data;
    }

    std::vector<Category> getUsualCategories()
    {
        using P = Part;
        std::vector<Category> all;
        for (const FileLabel& kind : getFileKinds())
        {
            all.push_back({ .name = std::string(kind.name), .label = kind.pLabel, .help = kind.pHelp, .parts = { P::LOOKS } });
            std::vector<Part>& parts = all.back().parts;
            const std::string_view name = kind.name;
            parts = name == "character" ? std::vector<P>{ P::LOOKS, P::MOVES, P::SOUNDS, P::BODY, P::BEHAVIOURS } : parts;
            parts = name == "player" ? std::vector<P>{ P::LOOKS, P::MOVES, P::SOUNDS, P::BODY, P::BEHAVIOURS, P::CONTROLS } : parts;
            parts = name == "interactable" ? std::vector<P>{ P::LOOKS, P::SOUNDS, P::BODY, P::BEHAVIOURS } : parts;
            parts = name == "environment" ? std::vector<P>{ P::LOOKS, P::BODY } : parts;
            parts = name == "effect" ? std::vector<P>{ P::EFFECTS } : parts;
        }
        CORE_ASSERT(!all.empty());
        CORE_ASSERT(all.back().name == "other");
        return all;
    }

    std::vector<Category> readCategories(const core::Data& library)
    {
        std::vector<Category> all = getUsualCategories();
        const core::Data& own = library.get("categories");
        const std::size_t usual = all.size();
        for (std::size_t i = 0; i < own.getCount(); i++)
        {
            const core::Data& one = own.at(i);
            const std::string name = one.get("name").getText();
            const auto known = std::find_if(all.begin(), all.end(), [&name](const Category& category) { return category.name == name; });
            if (name.empty() || (known != all.end() && known->isOwn))
            {
                continue;
            }
            Category category = { .name = name, .label = one.get("label").getText(startLarge(name)), .help = one.get("help").getText(), .parts = {}, .isOwn = true };
            for (std::size_t j = 0; j < one.get("parts").getCount(); j++)
            {
                const std::optional<Part> part = findPart(one.get("parts").at(j).getText());
                part.has_value() && !category.wants(*part) ? category.parts.push_back(*part) : void();
            }
            known != all.end() ? (void)(*known = std::move(category)) : (void)all.insert(all.end() - 1, std::move(category)); // "Something else" stays the last
        }
        CORE_ASSERT(all.size() >= usual);
        return all;
    }

    std::vector<ThingLine> listLines(const World& world, const ThingHelp& help, bool& isWhole)
    {
        CORE_ASSERT(help.pImporter != nullptr || isWhole);
        return world.getRoots().empty() ? std::vector<ThingLine>() : Lister(world, help).list(isWhole);
    }

    std::vector<ThingLine> listLines(const std::string& path, const ThingHelp& help, bool& isWhole)
    {
        if (engine::EffectDesign::isOne(path))
        {
            return { { .part = Part::EFFECTS, .name = getStem(path), .file = path } };
        }
        std::vector<ThingLine> lines = { { .part = Part::LOOKS, .name = std::filesystem::path(path).filename().string(), .file = path } };
        CORE_ASSERT(help.pImporter != nullptr);
        const FileFacts* pFacts = help.pImporter->findFacts(path);
        const engine::FileChoices& choices = help.pImporter->getChoices(path);
        isWhole = isWhole && help.pImporter->isKnown(path);
        std::vector<std::string> names;
        for (const FileFacts::Move& move : pFacts != nullptr ? pFacts->listMoves(choices) : std::vector<FileFacts::Move>())
        {
            names.push_back(move.name);
        }
        Lister::addMoveLines(lines, names, path);
        const FileLabel* pBody = choices.body.empty() || choices.body == "none" ? nullptr : findLabel(getFileBodies(), choices.body);
        if (choices.body == "walks" && isWhole)
        {
            Lister::addStoodIn(lines, names, choices.view == "top-down");
        }
        if (pBody != nullptr)
        {
            lines.push_back({ .part = Part::BODY, .name = pBody->pLabel });
        }
        CORE_ASSERT(!lines.empty());
        return lines;
    }

    std::vector<Behaviour> listBehaviours()
    {
        constexpr std::array<std::string_view, 9> OTHERS = { "Camera", "CameraShader", "StandIn", "InHand", "LookRound", "Theme", "Language", "Canvases", "Level" };
        std::vector<Behaviour> all;
        for (const objects::ComponentType& type : objects::getComponentTypes())
        {
            const bool isSorted = std::any_of(SORTED.begin(), SORTED.end(), [&type](const Sorted& each) { return each.type == type.name; });
            if (!isSorted && std::find(OTHERS.begin(), OTHERS.end(), type.name) == OTHERS.end())
            {
                all.push_back({ .name = type.name, .label = makeLabel(type.name), .help = type.help, .isOwn = !type.isUsual });
            }
        }
        const auto isBefore = [](const Behaviour& one, const Behaviour& other) { return one.isOwn != other.isOwn ? other.isOwn : one.name < other.name; };
        std::sort(all.begin(), all.end(), isBefore);
        CORE_ASSERT(std::any_of(all.begin(), all.end(), [](const Behaviour& each) { return each.name == objects::Walker::TYPE; }));
        return all;
    }

    bool isWalkedInto(const std::vector<ThingLine>& lines)
    {
        constexpr std::array<std::string_view, 4> KINDS = { objects::Pickup::TYPE, objects::Checkpoint::TYPE, objects::Goal::TYPE, objects::Harm::TYPE };
        CORE_ASSERT(lines.size() < 100000);
        return std::any_of(lines.begin(), lines.end(), [&KINDS](const ThingLine& line) { return std::find(KINDS.begin(), KINDS.end(), line.address) != KINDS.end(); });
    }

    std::string describeBehaviour(const std::string& type)
    {
        const std::string name = type.substr(0, type.find(':'));
        const objects::ComponentType* pType = objects::findComponentType(name);
        CORE_ASSERT(name.size() <= type.size());
        return pType != nullptr ? pType->help : std::string();
    }

    std::string describeWhen(const std::string& when)
    {
        struct Moment
        {
            std::string_view name;
            const char* pText;
        };
        constexpr std::array<Moment, 22> KNOWN = { {
            { ALWAYS, "All the time" },
            { AT_START, "Once, when it appears" },
            { WHEN_TOLD, "When it's told to" },
            { "footstep", "At each footstep" },
            { "land", "On landing" },
            { "PickedUp", "When it's picked up" },
            { "Opened", "When it opens" },
            { "Closed", "When it shuts" },
            { "Refused", "When someone hasn't got what it needs" },
            { "Hurt", "When it's hurt" },
            { "Healed", "When it gets better" },
            { "Died", "When it has no health left" },
            { "Noticed", "When it goes after someone" },
            { "LostSight", "When it loses sight of them" },
            { "Said", "With each line they say" },
            { "Agreed", "When they get what they wanted" },
            { "Remembered", "When someone comes by" },
            { "Won", "When the level is won" },
            { "Lifted", "When they pick something up" },
            { "LetGo", "When they let go of it" },
            { "Knocked", "When something bumps into it" },
            { "Clicked", "When it's clicked" },
        } };
        const auto it = std::find_if(KNOWN.begin(), KNOWN.end(), [&when](const Moment& moment) { return isSame(moment.name, when); });
        CORE_ASSERT(!when.empty());
        return it != KNOWN.end() ? it->pText : "With \"" + when + "\"";
    }

    std::string startLarge(const std::string& text)
    {
        std::string large = text;
        if (!large.empty())
        {
            large.front() = (char)std::toupper((unsigned char)large.front());
        }
        CORE_ASSERT(large.size() == text.size());
        return large;
    }
}
