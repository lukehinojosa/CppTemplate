#pragma once

#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>
#include <engine/FileChoices.h>
#include <objects/Id.h>

namespace engine
{
    class Bindings;
}

namespace objects
{
    class World;
}

namespace editor
{
    class Importer;

    // Everything in a game is made of the same few parts, whichever kind of thing it is and whoever sees to each of them
    enum class Part
    {
        LOOKS,
        MOVES,
        SOUNDS,
        BODY,
        BEHAVIOURS,
        CONTROLS,
        EFFECTS,
        EVENTS
    };
    constexpr std::size_t PART_COUNT = 8;

    enum class Role
    {
        ART,
        SOUND,
        DESIGN,
        CODE
    };
    struct RoleLabel
    {
        Role role = Role::ART;
        std::string_view name; // As it's kept and typed
        const char* pLabel = "";
        const char* pHelp = ""; // What they make
    };
    std::span<const RoleLabel> getRoles();
    const RoleLabel& getLabel(Role role);
    // By its name or label, or nothing
    std::optional<Role> findRole(std::string_view name);

    struct PartLabel
    {
        Part part = Part::LOOKS;
        std::optional<Role> role{}; // Whoever usually sees to it, or nothing for what's worked out
        std::string_view name; // As it's kept and typed
        std::string_view one; // Such as "sound", which works as well
        const char* pLabel = "";
        const char* pHelp = "";
        const char* pNone = ""; // What there is while there's none of it
    };
    std::span<const PartLabel> getParts();
    const PartLabel& getLabel(Part part);
    std::optional<Part> findPart(std::string_view name);

    // What things are sorted by. The usual ones are always there, and a project can have more of its own, or have other parts
    // be expected of one of those.
    struct Category
    {
        std::string name; // As it's kept, such as "character"
        std::string label;
        std::string help;
        std::vector<Part> parts; // That one of these isn't finished without
        bool isOwn = false; // The project's

        [[nodiscard]] bool wants(Part part) const;
        // As the project keeps one
        core::Data write() const;
    };
    std::vector<Category> getUsualCategories();
    // The usual ones with a project's own
    std::vector<Category> readCategories(const core::Data& library);

    // One of the things that a part is made up of, such as a sound
    struct ThingLine
    {
        Part part = Part::LOOKS;
        std::string name; // Such as "step"
        std::string about{}; // Such as "At each footstep"
        std::string file{}; // Of the project, if it's from one
        bool isStandIn = false; // Until there's a real one
        objects::Id object{}; // What it's on, and which of its components it is, when it's one
        objects::Id component{};
        std::string address{}; // That component as commands name it, such as "Sound:2"
        std::string inside{}; // The name of the object it's on, unless that's the outermost
        std::string when{}; // For a sound or an effect, as commands have it
        core::Data values{}; // What a behaviour is set to
    };
    // Such as for a coin, which works by being touched, so there's no need for anything solid
    [[nodiscard]] bool isWalkedInto(const std::vector<ThingLine>& lines);

    // Something to go by when there's more to say than what's in the file
    struct ThingHelp
    {
        Importer* pImporter = nullptr;
        const engine::Bindings* pControls = nullptr;
    };

    // All that a prefab has, by part. Whether it's all there is known once isWhole is still true, as files are read meanwhile.
    std::vector<ThingLine> listLines(const objects::World& world, const ThingHelp& help, bool& isWhole);
    // The same for a picture or a model that isn't part of anything yet
    std::vector<ThingLine> listLines(const std::string& path, const ThingHelp& help, bool& isWhole);

    // Something that a thing can do by itself
    struct Behaviour
    {
        std::string name; // Of the component
        std::string label;
        std::string help{};
        bool isOwn = false; // The project's
    };
    // The engine's, and then the project's own
    std::vector<Behaviour> listBehaviours();
    // What that kind of component does, or empty
    std::string describeBehaviour(const std::string& type);

    // When something is to be heard or seen, besides the name of a move, a mark or an event
    constexpr const char* ALWAYS = "always";
    constexpr const char* AT_START = "start";
    constexpr const char* WHEN_TOLD = "told";

    // When a sound or an effect goes off, such as "At each footstep"
    std::string describeWhen(const std::string& when);
    // With a large letter at its start
    std::string startLarge(const std::string& text);
}
