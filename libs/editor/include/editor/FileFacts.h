#pragma once

#include <optional>
#include <string>
#include <vector>

#include <engine/Math.h>

namespace engine
{
    class Image;
    class Model;
}

namespace editor
{
    // What can be told about a picture, a model or a sound from what's in it
    struct FileFacts
    {
        enum class Sort
        {
            OTHER,
            PICTURE,
            MODEL,
            SOUND
        };

        // An animation
        struct Move
        {
            std::string name;
            int frames = 0; // Of a picture's
            float seconds = 0.0f;
        };

        Sort sort = Sort::OTHER;
        std::vector<Move> moves{}; // None when it stays as it is

        int width = 0; // In pixels, of all of a picture, or one frame of a drawing
        int height = 0;
        bool isPixelArt = false;
        bool hasGaps = false; // Something to see through
        bool hasFrames = false; // Drawn as such, rather than side by side in one picture
        int frameWidth = 0; // Of those that seem to be side by side
        int frameHeight = 0;

        engine::Vector3 size{}; // In metres, as the model was made
        bool hasBones = false;

        float seconds = 0.0f; // Of a sound
        float loudest = 0.0f; // From 0 to 1

        static Sort findSort(const std::string& path);
        // A picture or a sound, from any thread
        static FileFacts read(const std::string& path);
        static FileFacts readPicture(const engine::Image& picture);
        // One that's finished, which was made that many times as large as in its file
        static FileFacts readModel(const engine::Model& model, float scale);

        // Such as "Pixel art, with 6 moves."
        std::string describe() const;
    };
}
