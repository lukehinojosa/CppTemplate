#pragma once

#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>
#include <engine/FileChoices.h>

namespace objects
{
    class Walker;
    class World;
}

namespace editor
{
    // Where something can be tried out before it's in any scene. Each is an ordinary scene with an empty place in it, which is
    // an object with a StandIn, so a project can have its own as well.
    struct StageView
    {
        std::string name; // As it's typed, such as "side"
        std::string label;
        std::string help;
        std::string file; // The scene
        bool isInHeadset = false;
        bool isOwn = false; // The project's
    };

    // Those that come with the editor, and then the project's own. Both folders are those with everything in them.
    std::vector<StageView> listStages(const std::string& folder, const std::string& projectFolder);
    // By its name or label, or null
    const StageView* findStage(std::span<const StageView> stages, std::string_view name);
    // The one that suits what a file is, or whoever is in it when it's a prefab
    std::string guessStage(const engine::FileChoices& choices, const std::string& path = {});

    // The stage's scene with a file in its empty place, or as it is for none. The game's folder is the working one.
    core::Result<core::Data> setStage(const core::Data& stage, const std::string& path, const engine::FileChoices& choices = {});
    // Who walks about there as that file, or null when it's only a stand-in or nobody
    objects::Walker* findPlayed(const objects::World& world, const std::string& path);

    // The words for how fast someone falls, from floaty to heavy
    struct FallWord
    {
        std::string_view name;
        float gravity;
    };
    std::span<const FallWord> getFallWords();
    // The nearest of them
    const FallWord& findFallWord(float gravity);
}
