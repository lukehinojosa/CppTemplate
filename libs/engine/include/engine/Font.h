#pragma once

#include <memory>
#include <string>

#include "Color.h"
#include "Math.h"
#include "TextureHandle.h"
#include "View.h"

namespace engine
{
    class Image;

    // Letters for drawing text in 2D, from a .ttf, .otf or .fnt file, freed with this object. Load it after the window
    // opens. Until it's loaded, or when the file is missing, text is drawn in the plain built-in font instead.
    class Font
    {
    public:
        static constexpr int USUAL_SIZE = 48;

        Font();
        // The size is how tall the letters are kept, in pixels. Text can be any size, but looks best at this or a bit
        // smaller. It has the letters of English and other European languages written like it; list any others wanted,
        // such as every one a translation uses.
        explicit Font(const std::string& path, int size = USUAL_SIZE, const std::string& extraLetters = {});
        ~Font();
        // The one that comes with the engine, Roboto
        static Font makePlain(int size = USUAL_SIZE);
        Font(Font&& other) noexcept;
        Font& operator=(Font&& other) noexcept;

        [[nodiscard]] bool isLoaded() const { return mpData != nullptr; }

        // For the engine's own files
        struct Data;
        [[nodiscard]] const Data* getData() const { return mpData.get(); }

    private:
        std::unique_ptr<Data> mpData;
    };

    // Placed by its top left, with letters this many pixels tall. It can have several lines.
    void drawText(const Font& font, const char* pText, Vector2 position, float size, Color color);
    // The same into a picture in memory. It's sharpest at the size the font was made with.
    void drawText(Image& image, const Font& font, const char* pText, Vector2 position, float size, Color color);
    // How much room it takes up
    Vector2 measureText(const Font& font, const char* pText, float size);

    // Letters for text in the 3D world, from a .ttf or .otf file, which stay sharp however near they're seen. It takes
    // longer to load than a Font, so do it at the start. Text is plain without it, as with that one.
    class Font3D
    {
    public:
        Font3D();
        explicit Font3D(const std::string& path, const std::string& extraLetters = {});
        // The same in two parts, for a Loader: any thread can read it, then the main one calls finish() until it gives true
        [[nodiscard]] bool read(const std::string& path, const std::string& extraLetters = {});
        [[nodiscard]] bool finish();
        // The one that comes with the engine, Roboto
        static Font3D makePlain(const std::string& extraLetters = {});
        ~Font3D();
        Font3D(Font3D&& other) noexcept;
        Font3D& operator=(Font3D&& other) noexcept;

        [[nodiscard]] bool isLoaded() const { return mpData != nullptr; }

        // For drawing letters with a shader of your own. The picture holds distances to their edges, which take REACH
        // pixels to go from all the way outside to all the way inside.
        static constexpr float REACH = 4.0f;
        static constexpr float ROOM = 4.0f; // Around each letter in the picture, in its pixels

        struct Letter
        {
            Rectangle part{}; // In the picture, in its pixels
            Vector2 offset{}; // From the start and top of the line
            float advance = 0.0f; // To the next letter
        };

        // By its Unicode number; a question mark when the font doesn't have it
        Letter getLetter(int number) const;
        TextureHandle getPicture() const;
        // In the picture's pixels
        float getLineHeight() const;

        // For the engine's own files
        struct Data;
        [[nodiscard]] const Data* getData() const { return mpData.get(); }

    private:
        struct FileBytes;
        struct Letters; // Until the graphics card has them
        [[nodiscard]] bool read(const FileBytes& file, const std::string& extraLetters);

        std::unique_ptr<Letters> mpLetters;
        std::unique_ptr<Data> mpData;
    };

    // For onDraw3D(), after the sky. The text is centred where the transform puts it, upright and facing +z, and only
    // shows from the front. The height is a line's, in metres. It isn't lit, so it's as bright at night.
    void drawText3D(const Font3D& font, const char* pText, const Matrix& transform, float height, Color color);
    Vector2 measureText3D(const Font3D& font, const char* pText, float height);

    // A transform for text, or anything else flat, that turns to whoever is looking while staying upright
    Matrix faceView(const View& view, Vector3 place);
}
