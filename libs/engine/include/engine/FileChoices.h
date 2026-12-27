#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>

#include "ModelChoices.h"
#include "Texture.h"
#include "TileChoices.h"

namespace engine
{
    // Of the files that games can load
    constexpr std::string_view PICTURE_ENDINGS = ".png .jpg .jpeg .aseprite .ase .psd .tga .bmp .gif .qoi";
    constexpr std::string_view MODEL_ENDINGS = ".glb .blend .fbx .obj";
    constexpr std::string_view SOUND_ENDINGS = ".wav .ogg .mp3 .qoa";
    constexpr std::string_view MUSIC_ENDINGS = ".song .wav .ogg .mp3 .qoa"; // The first is from the Music Maker

    // How someone who walks about feels to play. What isn't chosen is as usual.
    struct FeelChoices
    {
        std::optional<float> walkSpeed{}; // Metres a second. They run twice as fast.
        std::optional<float> jumpHeight{}; // Metres
        std::optional<float> gravity{}; // Less feels floaty

        [[nodiscard]] bool isUsual() const { return !walkSpeed.has_value() && !jumpHeight.has_value() && !gravity.has_value(); }
        static FeelChoices read(const core::Data& data);
        core::Data write() const;
    };

    // What was chosen about a picture, a model or a sound when it was brought into a project. It's kept in a file beside it,
    // such as hero.png.import, and whatever loads the file goes by it.
    struct FileChoices
    {
        std::vector<std::string> kinds{}; // What it is, such as "character". It can be several things.
        std::string view{}; // Where it'll be seen from, such as "side"
        std::optional<bool> isSmooth{}; // A picture, or with crisp pixels, or however the game wants it
        int frameWidth = 0; // Of a picture that's cut into frames
        int frameHeight = 0;
        float framesPerSecond = 10.0f;
        bool isByRow = false; // Each row of those is a move, rather than all of them being one
        TileChoices tiles{}; // Of a picture that levels are painted with
        float pixelsPerMetre = 0.0f; // Of a picture that stands in a world, or 0 for the usual
        float scale = 1.0f; // A model's, on top of the size it was made at
        float loudness = 1.0f; // A sound's
        std::vector<SurfaceChoices> surfaces{}; // A model's, only those that were changed
        std::vector<MoveChoices> moves{}; // And its animations, or a picture's
        std::vector<std::string> movesFrom{}; // Other models whose animations it does as well, such as "assets/person@walk.fbx"
        std::string body{}; // What a model has to bump into once it's put in a scene: "none", "still", "moves" or "walks"
        FeelChoices feel{}; // Of one that walks
        std::string preparedFrom{}; // Which contents of the original its prepared copy was made from

        // Of a file, or the usual ones when it has none
        static FileChoices read(const std::string& path);
        static FileChoices readFrom(const core::Data& data);
        core::Data write() const;

        Smoothing getSmoothing(Smoothing usual) const;
        // To change what was chosen about one, by its name in the file
        SurfaceChoices& changeSurface(const std::string& name);
        MoveChoices& changeMove(const std::string& from);
        // Null when nothing was
        const SurfaceChoices* findSurface(const std::string& name) const;
        const MoveChoices* findMove(const std::string& from) const;

        [[nodiscard]] bool isCut() const { return frameWidth > 0 && frameHeight > 0; }

        // Where a file's are kept
        static std::string findFile(const std::string& path) { return path + ".import"; }
        // Only another program can read some, such as Blender's. The editor keeps a copy that games can read beside each of
        // them, such as chest.blend.glb, and this gives its path. Any other file is its own.
        static std::string findReadable(const std::string& path);
        [[nodiscard]] static bool needsPreparing(std::string_view path);
    };
}
