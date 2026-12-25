#include "ui/Painter.h"

#include <algorithm>
#include <cmath>

#include <core/Assert.h>

#include "shaders/ui.frag.h"
#include "shaders/ui.vert.h"

namespace ui
{
    namespace
    {
        // As the shader has it
        constexpr float SHEEN = 1000.0f;
        constexpr float SHEEN_WIDTH = 0.35f; // Of the whole shape
        constexpr float SHEEN_SLANT = 0.5f;

        // A quad's corners, as which of the two cuts across and down each is on
        constexpr std::array<std::array<std::size_t, 2>, 4> ROUND = { { { 0, 0 }, { 0, 1 }, { 1, 1 }, { 1, 0 } } };

        constexpr float EDGE_ROOM = 1.0f; // Pixels past the edge, where it's partly covered

        Color fadeBy(Color color, float opacity)
        {
            return { color.r, color.g, color.b, (unsigned char)std::lround((float)color.a * std::clamp(opacity, 0.0f, 1.0f)) };
        }

        Vector2 twist(Vector2 point, Vector2 turn, Vector2 move)
        {
            return { point.x * turn.x - point.y * turn.y + move.x, point.x * turn.y + point.y * turn.x + move.y };
        }

        // Four corners, with one more for each side that's cut
        using Outline = core::FixedVector<engine::ShaderCorner, 8>;

        engine::ShaderCorner mixCorners(const engine::ShaderCorner& from, const engine::ShaderCorner& to, float amount)
        {
            CORE_ASSERT(amount >= 0.0f && amount <= 1.0f);
            return { engine::lerp(from.position, to.position, amount), engine::lerp(from.place, to.place, amount),
                     engine::lerp(from.spare, to.spare, amount), engine::lerp(from.spareZ, to.spareZ, amount), mix(from.color, to.color, amount) };
        }

        // Keeps the part that's at least this far in a direction
        Outline cutSide(const Outline& outline, Vector2 way, float least)
        {
            Outline kept;
            CORE_ASSERT(std::isfinite(least));
            for (std::size_t i = 0; i < outline.size(); i++)
            {
                const engine::ShaderCorner& from = outline[i];
                const engine::ShaderCorner& to = outline[(i + 1) % outline.size()];
                const float fromPast = engine::dot(from.position, way) - least;
                const float toPast = engine::dot(to.position, way) - least;
                if (fromPast >= 0.0f)
                {
                    (void)kept.push(from); // A shape with no dents never ends up with more than one more corner
                }
                if ((fromPast >= 0.0f) != (toPast >= 0.0f))
                {
                    (void)kept.push(mixCorners(from, to, std::clamp(fromPast / (fromPast - toPast), 0.0f, 1.0f)));
                }
            }
            CORE_ASSERT(kept.size() <= outline.size() + 1);
            return kept;
        }

        Color getColorAt(const Box& box, const Rectangle& area, Vector2 point)
        {
            const float angle = engine::toRadians(box.angle);
            const Vector2 way = { std::cos(angle), std::sin(angle) };
            const float reach = std::abs(way.x) * area.width + std::abs(way.y) * area.height;
            if (reach <= 0.0f)
            {
                return box.from;
            }
            return mix(box.from, box.to, engine::dot(point - getCenter(area), way) / reach + 0.5f);
        }
    }

    namespace
    {
        // Kept for as long as any painter has it
        std::shared_ptr<engine::Shader> shareShader()
        {
            static std::weak_ptr<engine::Shader> shared;
            std::shared_ptr<engine::Shader> pShader = shared.lock();
            if (pShader == nullptr)
            {
                pShader = std::make_shared<engine::Shader>(shaders::UI_VERT, shaders::UI_FRAG);
                shared = pShader;
            }
            CORE_ASSERT(pShader != nullptr);
            return pShader;
        }
    }

    const char* Painter::getVertexShader()
    {
        return shaders::UI_VERT;
    }

    void Painter::begin(float pixelsPerUnit, bool isOnScreen)
    {
        if (!CORE_ASSERT(!mIsDrawing) || !CORE_ASSERT(pixelsPerUnit > 0.0f))
        {
            return;
        }
        mpShader = mpShader == nullptr ? shareShader() : mpShader;
        if (!CORE_ASSERT(mpShader->isLoaded()))
        {
            return;
        }
        mPixels = pixelsPerUnit;
        mIsOnScreen = isOnScreen;
        mClip = EVERYWHERE;
        mIsDrawing = true;
        engine::beginShader(*mpShader);
    }

    void Painter::end()
    {
        if (mIsDrawing)
        {
            engine::endShader();
        }
        mIsDrawing = false;
    }

    Painter::Placed Painter::place(const Space& space, const Rectangle& area) const
    {
        const float scale = getScale(space);
        CORE_ASSERT(std::isfinite(scale));
        CORE_ASSERT(mPixels > 0.0f);
        Placed placed;
        placed.scale = scale * mPixels;
        if (space.isMoving && scale > 0.0f)
        {
            placed.area = { area.x * placed.scale, area.y * placed.scale, area.width * placed.scale, area.height * placed.scale };
            placed.turn = space.turn / scale;
            placed.move = space.move * mPixels;
            return placed;
        }
        const Vector2 start = toScreen(space, { area.x, area.y }) * mPixels;
        const Vector2 end = toScreen(space, { area.x + area.width, area.y + area.height }) * mPixels;
        const auto fit = [this](float at) { return mIsOnScreen ? std::round(at) : at; };
        placed.area = { fit(start.x), fit(start.y), fit(end.x) - fit(start.x), fit(end.y) - fit(start.y) };
        return placed;
    }

    Painter::Cuts Painter::makeCuts(float low, float high, const Cut& slice, const Cut& ends, float room)
    {
        CORE_ASSERT(high > low && room >= 0.0f);
        const float length = high - low;
        const float middle = (low + high) / 2.0f;
        const float sliceAt = std::min(slice.at, length / 2.0f);
        // The picture carries on past the edge at the rate it had there
        const float rate = sliceAt > 0.0f ? slice.place / sliceAt : (ends.place - ends.at) / length;
        Cuts cuts; // At most five of them, which always fit
        (void)cuts.push({ low - room, ends.at - rate * room });
        if (sliceAt > 0.0f)
        {
            (void)cuts.push({ low + sliceAt, ends.at + slice.place });
        }
        (void)cuts.push({ middle, (ends.at + ends.place) / 2.0f });
        if (sliceAt > 0.0f)
        {
            (void)cuts.push({ high - sliceAt, ends.place - slice.place });
        }
        (void)cuts.push({ high + room, ends.place + rate * room });
        return cuts;
    }

    Painter::Shape Painter::makeShape(const Space& space, const Box& box, const Picture* pPicture, float room) const
    {
        Shape shape;
        shape.placed = place(space, box.area);
        shape.opacity = space.opacity;
        const Rectangle& area = shape.placed.area;
        if (area.width <= 0.0f || area.height <= 0.0f)
        {
            return shape;
        }
        const float most = std::min(area.width, area.height) / 2.0f;
        const Corners& corners = box.corners;
        shape.radii = { corners.topLeft, corners.topRight, corners.bottomRight, corners.bottomLeft };
        for (float& radius : shape.radii)
        {
            CORE_ASSERT(radius >= 0.0f);
            radius = std::clamp(radius * shape.placed.scale, 0.0f, most);
        }
        Cut endsX = { 0.0f, 1.0f };
        Cut endsY = { 0.0f, 1.0f };
        Cut sliceX;
        Cut sliceY;
        if (pPicture != nullptr && CORE_ASSERT(pPicture->texture.width > 0 && pPicture->texture.height > 0))
        {
            const Vector2 whole = { (float)pPicture->texture.width, (float)pPicture->texture.height };
            const Rectangle part = pPicture->part.width > 0.0f ? pPicture->part : Rectangle{ 0.0f, 0.0f, whole.x, whole.y };
            endsX = { part.x / whole.x, (part.x + part.width) / whole.x };
            endsY = { part.y / whole.y, (part.y + part.height) / whole.y };
            const float size = (pPicture->sliceSize > 0.0f ? pPicture->sliceSize : pPicture->slice) * shape.placed.scale;
            sliceX = { size, pPicture->slice / whole.x };
            sliceY = { size, pPicture->slice / whole.y };
            shape.texture = pPicture->texture;
        }
        shape.across = makeCuts(area.x, area.x + area.width, sliceX, endsX, room);
        shape.down = makeCuts(area.y, area.y + area.height, sliceY, endsY, room);
        return shape;
    }

    bool Painter::trim(std::array<Cut, 2>& cell, float low, float high)
    {
        const Cut start = cell[0];
        const Cut end = cell[1];
        CORE_ASSERT(end.at >= start.at);
        CORE_ASSERT(high >= low);
        if (end.at <= low || start.at >= high || end.at <= start.at)
        {
            return false;
        }
        const float rate = (end.place - start.place) / (end.at - start.at);
        for (Cut& cut : cell)
        {
            const float at = std::clamp(cut.at, low, high);
            cut = { at, start.place + (at - start.at) * rate };
        }
        return true;
    }

    void Painter::drawCut(const engine::TextureHandle& texture, const Corners4& corners, const Placed& placed) const
    {
        if (placed.turn.y == 0.0f || mClip.width >= EVERYWHERE.width)
        {
            engine::drawCorners(texture, corners); // Already cut, as its edges are upright
            return;
        }
        Outline outline;
        for (const engine::ShaderCorner& corner : corners)
        {
            (void)outline.push(corner); // Has room for twice as many
        }
        const Rectangle clip = { mClip.x * mPixels, mClip.y * mPixels, mClip.width * mPixels, mClip.height * mPixels };
        outline = cutSide(outline, { 1.0f, 0.0f }, clip.x);
        outline = cutSide(outline, { -1.0f, 0.0f }, -clip.x - clip.width);
        outline = cutSide(outline, { 0.0f, 1.0f }, clip.y);
        outline = cutSide(outline, { 0.0f, -1.0f }, -clip.y - clip.height);
        CORE_ASSERT(outline.size() <= Outline::capacity());
        // Triangles from the first corner, each as four with the last one twice
        for (std::size_t i = 2; i < outline.size(); i++)
        {
            engine::drawCorners(texture, Corners4{ outline[0], outline[i - 1], outline[i], outline[i] });
        }
        CORE_ASSERT(mPixels > 0.0f);
    }

    Rectangle Painter::getClip(const Placed& placed) const
    {
        CORE_ASSERT(mPixels > 0.0f);
        const Rectangle clip = placed.turn.y == 0.0f ? mClip : EVERYWHERE;
        const Vector2 start = Vector2{ clip.x, clip.y } * mPixels - placed.move;
        return { start.x, start.y, clip.width * mPixels, clip.height * mPixels };
    }

    void Painter::emit(const Shape& shape, const Box& box) const
    {
        if (!mIsDrawing || shape.across.empty() || shape.opacity <= 0.0f)
        {
            return;
        }
        CORE_ASSERT(shape.down.size() >= 2);
        const Rectangle clip = getClip(shape.placed);
        for (std::size_t row = 0; row + 1 < shape.down.size(); row++)
        {
            std::array<Cut, 2> down = { shape.down[row], shape.down[row + 1] };
            if (!trim(down, clip.y, clip.y + clip.height))
            {
                continue;
            }
            for (std::size_t column = 0; column + 1 < shape.across.size(); column++)
            {
                std::array<Cut, 2> across = { shape.across[column], shape.across[column + 1] };
                if (trim(across, clip.x, clip.x + clip.width))
                {
                    emitCell(shape, box, across, down);
                }
            }
        }
    }

    void Painter::emitCell(const Shape& shape, const Box& box, const std::array<Cut, 2>& across, const std::array<Cut, 2>& down) const
    {
        const Rectangle& area = shape.placed.area;
        const Vector2 middle = getCenter(area);
        // Which corner it's nearest, as each has its own roundness
        const bool isRight = across[0].at + across[1].at > 2.0f * middle.x;
        const bool isBottom = down[0].at + down[1].at > 2.0f * middle.y;
        const float radius = isBottom ? (isRight ? shape.radii[2] : shape.radii[3]) : (isRight ? shape.radii[1] : shape.radii[0]);
        CORE_ASSERT(radius >= 0.0f);
        Corners4 corners;
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            const Cut& x = across[ROUND[i][0]];
            const Cut& y = down[ROUND[i][1]];
            const Vector2 point = { x.at, y.at };
            const Vector2 edge = { isRight ? x.at - area.x - area.width : area.x - x.at, isBottom ? y.at - area.y - area.height : area.y - y.at };
            engine::ShaderCorner& corner = corners[i];
            corner.position = twist(point, shape.placed.turn, shape.placed.move);
            corner.place = { x.place, y.place };
            if (shape.kind >= SHEEN)
            {
                // How far it is from the middle of the band, which leans over
                const float slant = SHEEN_SLANT * area.height / area.width;
                corner.place = { (x.place + (y.place - 0.5f) * slant) / SHEEN_WIDTH, 0.0f };
            }
            corner.spare = { edge.x + radius, edge.y + radius, radius };
            corner.spareZ = shape.kind;
            corner.color = fadeBy(getColorAt(box, area, point), shape.opacity);
        }
        drawCut(shape.texture, corners, shape.placed);
    }

    void Painter::drawBox(const Space& space, const Box& box, const Picture* pPicture)
    {
        CORE_ASSERT(mIsDrawing);
        if (box.from.a == 0 && box.to.a == 0)
        {
            return;
        }
        emit(makeShape(space, box, pPicture, EDGE_ROOM), box);
    }

    void Painter::drawBorder(const Space& space, const Box& box, float width)
    {
        CORE_ASSERT(width >= 0.0f);
        if (width <= 0.0f || (box.from.a == 0 && box.to.a == 0))
        {
            return;
        }
        Shape shape = makeShape(space, box, nullptr, EDGE_ROOM);
        const float pixels = width * shape.placed.scale;
        shape.kind = space.isMoving || !mIsOnScreen ? std::max(pixels, 1.0f) : std::max(std::round(pixels), 1.0f);
        CORE_ASSERT(shape.kind < SHEEN);
        emit(shape, box);
    }

    void Painter::drawShadow(const Space& space, const Box& box, float softness)
    {
        CORE_ASSERT(softness >= 0.0f);
        if (box.from.a == 0)
        {
            return;
        }
        const float pixels = softness * getScale(space) * mPixels;
        if (pixels < 1.0f)
        {
            emit(makeShape(space, box, nullptr, EDGE_ROOM), box);
            return;
        }
        Box rounder = box;
        for (float* pRadius : { &rounder.corners.topLeft, &rounder.corners.topRight, &rounder.corners.bottomRight, &rounder.corners.bottomLeft })
        {
            *pRadius += softness / 2.0f; // Or a soft shadow still shows a sharp corner
        }
        Shape shape = makeShape(space, rounder, nullptr, pixels);
        shape.kind = -pixels;
        emit(shape, rounder);
    }

    void Painter::drawSheen(const Space& space, const Box& box, float place, Color color)
    {
        CORE_ASSERT(place >= 0.0f && place <= 1.0f);
        Box band = box;
        band.from = color;
        band.to = color;
        Shape shape = makeShape(space, band, nullptr, EDGE_ROOM);
        shape.kind = SHEEN;
        const Rectangle& area = shape.placed.area;
        if (!CORE_ASSERT(area.width > 0.0f))
        {
            return;
        }
        // From wholly off one side to wholly off the other
        const float reach = SHEEN_WIDTH + SHEEN_SLANT / 2.0f * area.height / area.width;
        for (Cut& cut : shape.across)
        {
            cut.place -= engine::lerp(-reach, 1.0f + reach, place);
        }
        emit(shape, band);
    }

    void Painter::drawWithShader(const Space& space, const Box& box, const Picture* pPicture, engine::Shader& shader, float time)
    {
        if (!CORE_ASSERT(shader.isLoaded()) || !mIsDrawing)
        {
            return;
        }
        const Shape shape = makeShape(space, box, pPicture, EDGE_ROOM);
        engine::endShader();
        shader.set("time", time);
        shader.set("size", Vector2{ shape.placed.area.width, shape.placed.area.height });
        shader.set("scale", shape.placed.scale);
        engine::beginShader(shader);
        emit(shape, box);
        engine::endShader();
        engine::beginShader(*mpShader);
    }

    void Painter::drawText(const engine::Font3D& font, const TextSpec& spec, const Space& space, const Rectangle& area, const char* pText,
                           const TextLook& look, float mostWidth)
    {
        if (!CORE_ASSERT(pText != nullptr) || !mIsDrawing || !font.isLoaded() || look.color.a == 0)
        {
            return;
        }
        const float height = spec.size * spec.lineHeight;
        const Vector2 room = measureText(font, spec, pText, mostWidth);
        CORE_ASSERT(height > 0.0f);
        float top = area.y + (area.height - room.y) / 2.0f + look.shift.y;
        TextLook faded = look;
        faded.color = fadeBy(look.color, space.opacity);
        TextLine line;
        const char* pNext = pText;
        // Bounded: every line takes at least one letter
        while (readLine(font, spec, pNext, mostWidth, line))
        {
            const float spare = area.width - line.width;
            const float left = area.x + look.shift.x + (spec.align == TextAlign::LEFT ? 0.0f : spec.align == TextAlign::MIDDLE ? spare / 2.0f : spare);
            drawLine(font, spec, place(space, { left, top, line.width, height }), line, faded);
            top += height;
        }
    }

    void Painter::drawLine(const engine::Font3D& font, const TextSpec& spec, const Placed& placed, const TextLine& line, const TextLook& look) const
    {
        const float scale = spec.size * placed.scale / font.getLineHeight();
        if (!CORE_ASSERT(scale > 0.0f) || !CORE_ASSERT(line.pStart != nullptr))
        {
            return;
        }
        // Capitals sit in the middle of the line, which looks right whatever the font
        const engine::Font3D::Letter capital = font.getLetter('H');
        const float above = (capital.offset.y + engine::Font3D::ROOM) * scale;
        const float below = (capital.offset.y + capital.part.height - engine::Font3D::ROOM) * scale;
        const float foot = placed.area.y + (placed.area.height + below - above) / 2.0f;
        const bool isStill = mIsOnScreen && placed.move.x == 0.0f && placed.move.y == 0.0f;
        Vector2 start = { placed.area.x, (isStill ? std::round(foot) : foot) - below };
        const char* pNext = line.pStart;
        // Bounded: each letter is drawn once, up to the end of the line
        while (pNext < line.pEnd)
        {
            const int letter = readLetter(pNext);
            const int number = spec.isUpper ? toUpper(letter) : letter;
            if (number > ' ')
            {
                Placed letterPlace = placed;
                letterPlace.scale = scale;
                TextLook letterLook = look;
                letterLook.extra = look.extra * placed.scale;
                drawLetter(font, number, letterPlace, start, letterLook);
            }
            start.x += font.getLetter(number).advance * scale + spec.letterGap * spec.size * placed.scale;
        }
    }

    void Painter::drawLetter(const engine::Font3D& font, int number, const Placed& placed, Vector2 start, const TextLook& look) const
    {
        const engine::TextureHandle picture = font.getPicture();
        const engine::Font3D::Letter letter = font.getLetter(number);
        const Rectangle& part = letter.part;
        if (!CORE_ASSERT(picture.width > 0 && picture.height > 0) || !CORE_ASSERT(placed.scale > 0.0f))
        {
            return;
        }
        const float left = start.x + letter.offset.x * placed.scale;
        const float top = start.y + letter.offset.y * placed.scale;
        std::array<Cut, 2> across = { { { left, part.x / (float)picture.width },
                                        { left + part.width * placed.scale, (part.x + part.width) / (float)picture.width } } };
        std::array<Cut, 2> down = { { { top, part.y / (float)picture.height },
                                      { top + part.height * placed.scale, (part.y + part.height) / (float)picture.height } } };
        const Rectangle clip = getClip(placed);
        if (!trim(across, clip.x, clip.x + clip.width) || !trim(down, clip.y, clip.y + clip.height))
        {
            return;
        }
        const float sharpness = std::max(engine::Font3D::REACH * placed.scale, 1.0f);
        // An outline can't be wider than the room there is round a letter in the picture
        const float extra = std::min(look.extra, std::max((sharpness - 1.0f) / 2.0f, 0.0f));
        Corners4 corners;
        for (std::size_t i = 0; i < corners.size(); i++)
        {
            const Cut& x = across[ROUND[i][0]];
            const Cut& y = down[ROUND[i][1]];
            corners[i] = { twist({ x.at, y.at }, placed.turn, placed.move), { x.place, y.place }, { sharpness, extra, -1.0f }, 0.0f, look.color };
        }
        drawCut(picture, corners, placed);
    }
}
