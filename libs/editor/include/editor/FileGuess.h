#pragma once

#include <span>
#include <string>
#include <string_view>
#include <vector>

#include <engine/FileChoices.h>
#include <engine/Skeleton.h>
#include <engine/SpriteSheet.h>

#include "FileFacts.h"

namespace editor
{
    // One of the things that can be chosen about a file, such as what it is
    struct FileLabel
    {
        std::string_view name; // As it's kept and typed, such as "first-person"
        const char* pLabel;
        const char* pHelp;
    };
    // What it is, of which it can be several, and where it'll be seen from. Neither is ever final.
    std::span<const FileLabel> getFileKinds();
    std::span<const FileLabel> getFileViews();
    // What a model or a drawing has to bump into once it's in a scene
    std::span<const FileLabel> getFileBodies();
    // By its name or label, or null
    const FileLabel* findLabel(std::span<const FileLabel> labels, std::string_view name);

    // What someone would most likely choose for a file, going by what's in it, what it's called, and what was chosen for
    // the rest of the project's
    engine::FileChoices guessChoices(const FileFacts& facts, const std::string& path, std::span<const engine::FileChoices> others = {});
    // A body that suits what a model or a drawing is, which its name can also tell of
    std::string guessBody(const FileFacts& facts, std::span<const std::string> kinds, const std::string& path);

    // What a model or a drawing that was put in a scene does while nothing else is asked of it: stand about, or the one thing
    // it can. Or empty.
    std::string guessMove(const engine::Skeleton& skeleton);
    std::string guessMove(const engine::SpriteSheet& sheet);

    // Such as "Character, side view", or nothing when nothing was chosen
    std::string describeChoices(const engine::FileChoices& choices);
}
