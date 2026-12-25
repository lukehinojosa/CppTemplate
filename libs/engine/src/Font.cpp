#include "engine/Font.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

#include <raylib.h>
#include <rlgl.h>

#include "engine/DrawSettings.h"
#include "engine/Shader.h"
#include "engine/Texture.h"
#include "files/Roboto.h"
#include "shaders/text3d.frag.h"
#include "shaders/text3d.vert.h"

#include "core/Assert.h"

namespace engine
{
    namespace
    {
        constexpr int DISTANCE_SIZE = 48; // Pixels each 3D letter is kept at

        struct LetterRange
        {
            int first = 0;
            int last = 0;
        };

        // As Unicode numbers them: English, the accented letters, then quotes, dashes and the like
        constexpr std::array<LetterRange, 8> USUAL_LETTERS = { { { 0x20, 0x7E },
                                                                 { 0xA0, 0x17F },
                                                                 { 0x2013, 0x2014 },
                                                                 { 0x2018, 0x201E },
                                                                 { 0x2022, 0x2022 },
                                                                 { 0x2026, 0x2026 },
                                                                 { 0x20AC, 0x20AC },
                                                                 { 0x2122, 0x2122 } } };

        std::vector<int> listLetters(const std::string& extra)
        {
            std::vector<int> letters;
            for (const LetterRange& range : USUAL_LETTERS)
            {
                for (int letter = range.first; letter <= range.last; letter++)
                {
                    letters.push_back(letter);
                }
            }
            int count = 0;
            int* pExtra = LoadCodepoints(extra.c_str(), &count);
            for (int i = 0; i < count && pExtra != nullptr; i++)
            {
                if (pExtra[i] >= ' ')
                {
                    letters.push_back(pExtra[i]);
                }
            }
            UnloadCodepoints(pExtra);
            std::sort(letters.begin(), letters.end());
            letters.erase(std::unique(letters.begin(), letters.end()), letters.end());
            CORE_ASSERT(!letters.empty());
            return letters;
        }

        [[nodiscard]] bool isBuiltIn(const ::Font& font)
        {
            return font.texture.id == GetFontDefault().texture.id;
        }

        void freeFont(const ::Font& font)
        {
            CORE_ASSERT(font.glyphs != nullptr);
            CORE_ASSERT(font.recs != nullptr);
            if (IsWindowReady())
            {
                UnloadFont(font);
                return;
            }
            // The window took the texture with it
            UnloadFontData(font.glyphs, font.glyphCount);
            MemFree(font.recs);
        }

        // Each letter's picture holds distances to its edge. The atlas they're all on is empty when the file can't be read.
        ::Font readDistances(const unsigned char* pFile, int size, const std::vector<int>& letters, ::Image& atlas)
        {
            CORE_ASSERT(pFile != nullptr && size > 0);
            CORE_ASSERT(!letters.empty());
            ::Font font{};
            font.baseSize = DISTANCE_SIZE;
            font.glyphs = LoadFontData(pFile, size, DISTANCE_SIZE, letters.data(), (int)letters.size(), FONT_SDF, &font.glyphCount);
            if (font.glyphs == nullptr || font.glyphCount == 0)
            {
                return font;
            }
            constexpr int ROOM = 2; // Between letters, so they don't run together when seen small
            constexpr int PACK_TIGHTLY = 1;
            atlas = GenImageFontAtlas(font.glyphs, &font.recs, font.glyphCount, DISTANCE_SIZE, ROOM, PACK_TIGHTLY);
            CORE_ASSERT(atlas.data != nullptr);
            return font;
        }
    }

    struct Font::Data
    {
        explicit Data(::Font loaded) : font(loaded) {}
        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;
        ~Data() { freeFont(font); }

        ::Font font;
    };

    struct Font3D::Data
    {
        explicit Data(::Font loaded) : font(loaded), shader(shaders::TEXT3D_VERT, shaders::TEXT3D_FRAG) {}
        Data(const Data&) = delete;
        Data& operator=(const Data&) = delete;
        ~Data() { freeFont(font); }

        ::Font font;
        Shader shader;
    };

    namespace
    {
        ::Font toRaylib(const Font& font)
        {
            CORE_ASSERT(IsWindowReady());
            return font.isLoaded() ? font.getData()->font : GetFontDefault();
        }

        // The built-in one's letters touch without a gap
        float getGap(const Font& font, float size)
        {
            return font.isLoaded() ? 0.0f : size / 10.0f;
        }
    }

    Font::Font() = default;
    Font::~Font() = default;
    Font::Font(Font&& other) noexcept = default;
    Font& Font::operator=(Font&& other) noexcept = default;

    Font::Font(const std::string& path, int size, const std::string& extraLetters)
    {
        if (!CORE_ASSERT(IsWindowReady()) || !CORE_ASSERT(size > 0))
        {
            return;
        }
        if (!FileExists(path.c_str()))
        {
            TraceLog(LOG_WARNING, "FONT: couldn't find %s", path.c_str());
            return;
        }
        const std::vector<int> letters = listLetters(extraLetters);
        ::Font loaded = IsFileExtension(path.c_str(), ".fnt") ? LoadFont(path.c_str())
                                                              : LoadFontEx(path.c_str(), size, letters.data(), (int)letters.size());
        // raylib gives its built-in font when it can't read the file
        if (loaded.texture.id == 0 || isBuiltIn(loaded))
        {
            return;
        }
        GenTextureMipmaps(&loaded.texture);
        SetTextureFilter(loaded.texture, TEXTURE_FILTER_TRILINEAR);
        mpData = std::make_unique<Data>(loaded);
    }

    Font Font::makePlain(int size)
    {
        Font font;
        if (!CORE_ASSERT(IsWindowReady()) || !CORE_ASSERT(size > 0))
        {
            return font;
        }
        const std::vector<int> letters = listLetters({});
        ::Font loaded = LoadFontFromMemory(".ttf", (const unsigned char*)files::ROBOTO, (int)sizeof(files::ROBOTO), size, letters.data(), (int)letters.size());
        if (loaded.texture.id != 0 && !isBuiltIn(loaded))
        {
            SetTextureFilter(loaded.texture, TEXTURE_FILTER_BILINEAR);
            font.mpData = std::make_unique<Data>(loaded);
        }
        return font;
    }

    void drawText(const Font& font, const char* pText, Vector2 position, float size, Color color)
    {
        if (!CORE_ASSERT(pText != nullptr) || !CORE_ASSERT(size > 0.0f))
        {
            return;
        }
        DrawTextEx(toRaylib(font), pText, position, size, getGap(font, size), color);
    }

    void drawText(Image& image, const Font& font, const char* pText, Vector2 position, float size, Color color)
    {
        if (!CORE_ASSERT(pText != nullptr) || !CORE_ASSERT(size > 0.0f) || !CORE_ASSERT(!image.isEmpty()))
        {
            return;
        }
        ::Image lent = { image.getPixels().data(), image.getWidth(), image.getHeight(), 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        ImageDrawTextEx(&lent, toRaylib(font), pText, position, size, getGap(font, size), color);
    }

    Vector2 measureText(const Font& font, const char* pText, float size)
    {
        if (!CORE_ASSERT(pText != nullptr) || !CORE_ASSERT(size > 0.0f))
        {
            return {};
        }
        return MeasureTextEx(toRaylib(font), pText, size, getGap(font, size));
    }

    struct Font3D::Letters
    {
        Letters() = default;
        Letters(const Letters&) = delete;
        Letters& operator=(const Letters&) = delete;
        ~Letters()
        {
            UnloadImage(atlas);
            UnloadFontData(font.glyphs, font.glyphCount);
            MemFree(font.recs);
        }

        ::Font font{};
        ::Image atlas{};
    };

    Font3D::Font3D() = default;
    Font3D::~Font3D() = default;
    Font3D::Font3D(Font3D&& other) noexcept = default;
    Font3D& Font3D::operator=(Font3D&& other) noexcept = default;

    struct Font3D::FileBytes
    {
        const unsigned char* pBytes = nullptr;
        int size = 0;
    };

    Font3D::Font3D(const std::string& path, const std::string& extraLetters)
    {
        if (CORE_ASSERT(IsWindowReady()) && read(path, extraLetters))
        {
            const bool isFinished = finish();
            CORE_ASSERT(isFinished);
        }
    }

    Font3D Font3D::makePlain(const std::string& extraLetters)
    {
        Font3D font;
        if (CORE_ASSERT(IsWindowReady()) && font.read({ (const unsigned char*)files::ROBOTO, (int)sizeof(files::ROBOTO) }, extraLetters))
        {
            const bool isFinished = font.finish();
            CORE_ASSERT(isFinished);
        }
        CORE_ASSERT(font.isLoaded());
        return font;
    }

    bool Font3D::read(const std::string& path, const std::string& extraLetters)
    {
        int size = 0;
        unsigned char* pFile = FileExists(path.c_str()) ? LoadFileData(path.c_str(), &size) : nullptr;
        const bool isRead = pFile != nullptr && size > 0 && read({ pFile, size }, extraLetters);
        UnloadFileData(pFile);
        if (!isRead)
        {
            TraceLog(LOG_WARNING, "FONT: couldn't read %s", path.c_str());
        }
        return isRead;
    }

    bool Font3D::read(const FileBytes& file, const std::string& extraLetters)
    {
        CORE_ASSERT(file.pBytes != nullptr && file.size > 0);
        mpLetters = std::make_unique<Letters>();
        mpLetters->font = readDistances(file.pBytes, file.size, listLetters(extraLetters), mpLetters->atlas);
        if (mpLetters->atlas.data == nullptr)
        {
            mpLetters.reset();
        }
        return mpLetters != nullptr;
    }

    bool Font3D::finish()
    {
        if (mpLetters == nullptr)
        {
            return true;
        }
        ::Font loaded = std::exchange(mpLetters->font, {});
        loaded.texture = LoadTextureFromImage(mpLetters->atlas);
        mpLetters.reset();
        CORE_ASSERT(loaded.texture.id != 0);
        GenTextureMipmaps(&loaded.texture);
        SetTextureFilter(loaded.texture, TEXTURE_FILTER_TRILINEAR);
        mpData = std::make_unique<Data>(loaded);
        if (CORE_ASSERT(mpData->shader.isLoaded()))
        {
            const Vector2 edgeSize = { REACH / (float)loaded.texture.width, REACH / (float)loaded.texture.height };
            mpData->shader.set("edgeSize", edgeSize);
        }
        return true;
    }

    Font3D::Letter Font3D::getLetter(int number) const
    {
        if (!CORE_ASSERT(isLoaded()) || !CORE_ASSERT(number >= 0))
        {
            return {};
        }
        // They're kept in order, so finding one is quick
        const ::Font& font = mpData->font;
        const std::span<const GlyphInfo> letters(font.glyphs, (std::size_t)font.glyphCount);
        const auto isBefore = [](const GlyphInfo& letter, int wanted)
        {
            return letter.value < wanted;
        };
        auto found = std::lower_bound(letters.begin(), letters.end(), number, isBefore);
        if (found == letters.end() || found->value != number)
        {
            found = std::lower_bound(letters.begin(), letters.end(), (int)'?', isBefore);
        }
        if (found == letters.end())
        {
            return {};
        }
        const Rectangle part = font.recs[found - letters.begin()];
        const float advance = found->advanceX != 0 ? (float)found->advanceX : part.width;
        return { part, { (float)found->offsetX, (float)found->offsetY }, advance };
    }

    TextureHandle Font3D::getPicture() const
    {
        return isLoaded() ? mpData->font.texture : TextureHandle{};
    }

    float Font3D::getLineHeight() const
    {
        return isLoaded() ? (float)mpData->font.baseSize : (float)DISTANCE_SIZE;
    }

    namespace
    {
        // The letters of a font in 3D, with the sizes and gaps of one line
        struct LineMaker
        {
            ::Font font;
            float scale = 1.0f; // Metres per pixel of the font's picture
            float gap = 0.0f;

            LineMaker(const Font3D& from, float height)
                : font(from.isLoaded() ? from.getData()->font : GetFontDefault()), scale(height / (float)font.baseSize),
                  gap(from.isLoaded() ? 0.0f : height / 10.0f)
            {
                CORE_ASSERT(font.baseSize > 0);
            }

            float getAdvance(int letter) const
            {
                CORE_ASSERT(letter >= 0 && letter < font.glyphCount);
                const int advance = font.glyphs[letter].advanceX;
                return (advance != 0 ? (float)advance : font.recs[letter].width) * scale + gap;
            }

            float measure(std::string_view line) const
            {
                float width = 0.0f;
                int bytes = 1;
                for (std::size_t i = 0; i < line.size(); i += (std::size_t)std::max(bytes, 1))
                {
                    width += getAdvance(GetGlyphIndex(font, GetCodepointNext(&line[i], &bytes)));
                }
                CORE_ASSERT(width >= 0.0f);
                return width;
            }

            void drawLetter(int letter, Vector2 start, const Matrix& transform) const
            {
                CORE_ASSERT(letter >= 0 && letter < font.glyphCount);
                const Rectangle& part = font.recs[letter];
                const GlyphInfo& glyph = font.glyphs[letter];
                const float left = start.x + (float)glyph.offsetX * scale;
                const float top = start.y - (float)glyph.offsetY * scale;
                // Anticlockwise from the top left
                constexpr std::array<Vector2, 4> CORNERS = { { { 0.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 0.0f } } };
                for (const Vector2& corner : CORNERS)
                {
                    const Vector3 flat = { left + corner.x * part.width * scale, top - corner.y * part.height * scale, 0.0f };
                    const Vector3 place = engine::transform(flat, transform);
                    rlTexCoord2f((part.x + corner.x * part.width) / (float)font.texture.width,
                                 (part.y + corner.y * part.height) / (float)font.texture.height);
                    rlVertex3f(place.x, place.y, place.z);
                }
            }

            void draw(std::string_view line, Vector2 start, const Matrix& transform) const
            {
                CORE_ASSERT(std::isfinite(start.x) && std::isfinite(start.y));
                int bytes = 1;
                for (std::size_t i = 0; i < line.size(); i += (std::size_t)std::max(bytes, 1))
                {
                    const int codepoint = GetCodepointNext(&line[i], &bytes);
                    const int letter = GetGlyphIndex(font, codepoint);
                    if (codepoint > ' ')
                    {
                        drawLetter(letter, start, transform);
                    }
                    start.x += getAdvance(letter);
                }
            }
        };

        std::vector<std::string_view> splitLines(std::string_view text)
        {
            std::vector<std::string_view> lines;
            std::size_t start = 0;
            for (std::size_t i = 0; i < text.size(); i++)
            {
                if (text[i] == '\n')
                {
                    lines.push_back(text.substr(start, i - start));
                    start = i + 1;
                }
            }
            lines.push_back(text.substr(start));
            CORE_ASSERT(!lines.empty());
            return lines;
        }
    }

    void drawText3D(const Font3D& font, const char* pText, const Matrix& transform, float height, Color color)
    {
        if (!CORE_ASSERT(pText != nullptr) || !CORE_ASSERT(height > 0.0f))
        {
            return;
        }
        const LineMaker maker(font, height);
        const std::vector<std::string_view> lines = splitLines(pText);
        // The corners of neighbouring letters overlap, and mustn't hide each other
        setDepthWrite(false);
        if (font.isLoaded())
        {
            beginShader(font.getData()->shader);
        }
        rlSetTexture(maker.font.texture.id);
        rlBegin(RL_QUADS);
        rlColor4ub(color.r, color.g, color.b, color.a);
        rlNormal3f(0.0f, 0.0f, 1.0f);
        float top = (float)lines.size() * height / 2.0f;
        for (const std::string_view line : lines)
        {
            maker.draw(line, { -maker.measure(line) / 2.0f, top }, transform);
            top -= height;
        }
        rlEnd();
        rlSetTexture(0);
        if (font.isLoaded())
        {
            endShader();
        }
        setDepthWrite(true);
    }

    Vector2 measureText3D(const Font3D& font, const char* pText, float height)
    {
        if (!CORE_ASSERT(pText != nullptr) || !CORE_ASSERT(height > 0.0f))
        {
            return {};
        }
        const LineMaker maker(font, height);
        const std::vector<std::string_view> lines = splitLines(pText);
        float widest = 0.0f;
        for (const std::string_view line : lines)
        {
            widest = std::max(widest, maker.measure(line));
        }
        return { widest, (float)lines.size() * height };
    }

    Matrix faceView(const View& view, Vector3 place)
    {
        const Vector3 away = view.head - place;
        if (length(away) < 0.0001f)
        {
            return makeTranslation(place);
        }
        const Vector3 forward = normalize(away);
        Vector3 aside = cross({ 0.0f, 1.0f, 0.0f }, forward);
        // From straight above or below there's no upright, so it goes along with the picture instead
        constexpr float STEEPEST = 0.999f;
        if (std::abs(forward.y) > STEEPEST)
        {
            const Vector3 viewRight = { view.view.m0, view.view.m4, view.view.m8 };
            const Vector3 viewUp = { view.view.m1, view.view.m5, view.view.m9 };
            aside = std::abs(dot(viewRight, forward)) < 0.9f ? viewRight : viewUp;
        }
        const Vector3 up = normalize(cross(forward, aside));
        const Vector3 right = cross(up, forward);
        CORE_ASSERT(std::isfinite(right.x) && std::isfinite(up.y));
        Matrix facing = makeTranslation(place);
        facing.m0 = right.x;
        facing.m1 = right.y;
        facing.m2 = right.z;
        facing.m4 = up.x;
        facing.m5 = up.y;
        facing.m6 = up.z;
        facing.m8 = forward.x;
        facing.m9 = forward.y;
        facing.m10 = forward.z;
        return facing;
    }
}
