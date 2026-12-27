#include <algorithm>
#include <cmath>
#include <utility>

#include <imgui.h>

#include <core/Assert.h>

#include "PixelWindow.h"

// Where the Pixel Editor is drawn in
namespace editor
{
    namespace
    {
        constexpr float LEAST_ZOOM = 0.125f;
        constexpr float MOST_ZOOM = 64.0f;
        constexpr engine::Color BEFORE = { 240, 70, 70, 255 };
        constexpr engine::Color AFTER = { 80, 130, 250, 255 };

        void drawPicture(const engine::Texture& picture, ImVec2 low, ImVec2 high, ImU32 tint)
        {
            CORE_ASSERT(low.x <= high.x && low.y <= high.y);
            if (picture.isLoaded())
            {
                ImGui::GetWindowDrawList()->AddImage((ImTextureID)picture.getHandle().id, low, high, { 0.0f, 0.0f }, { 1.0f, 1.0f }, tint);
            }
        }

        // Mostly one colour, so that it's told apart from what's drawn on
        engine::Image makeGhost(engine::Image picture, engine::Color color)
        {
            CORE_ASSERT(!picture.isEmpty());
            const auto join = [](int from, int to) { return (unsigned char)((from + to * 2) / 3); };
            for (engine::Color& pixel : picture.getPixels())
            {
                pixel = { join(pixel.r, color.r), join(pixel.g, color.g), join(pixel.b, color.b), pixel.a };
            }
            return picture;
        }

        // Without anything that changes on the graphics card when it's the same size as before
        void show(engine::Texture& texture, const engine::Image& picture)
        {
            CORE_ASSERT(!picture.isEmpty());
            if (texture.isLoaded() && texture.getWidth() == picture.getWidth() && texture.getHeight() == picture.getHeight())
            {
                texture.update(std::as_bytes(picture.getPixels()));
                return;
            }
            texture = engine::Texture(picture);
            texture.setSmoothing(engine::Smoothing::NONE);
        }

        // Dark and light by turns, so that it's seen on anything
        void drawDashed(ImVec2 from, ImVec2 to)
        {
            constexpr float DASH = 4.0f;
            const float length = std::max(std::abs(to.x - from.x), std::abs(to.y - from.y));
            const ImVec2 way = { to.x == from.x ? 0.0f : 1.0f, to.y == from.y ? 0.0f : 1.0f };
            const float walked = std::fmod((float)ImGui::GetTime() * 12.0f, DASH * 2.0f);
            ImDrawList& list = *ImGui::GetWindowDrawList();
            CORE_ASSERT(length >= 0.0f);
            list.AddLine(from, to, IM_COL32(20, 20, 24, 255));
            for (int i = -1; walked + (float)i * DASH * 2.0f < length; i++)
            {
                const float at = walked + (float)i * DASH * 2.0f;
                const float start = std::max(at, 0.0f);
                const float end = std::min(at + DASH, length);
                end > start ? list.AddLine({ from.x + way.x * start, from.y + way.y * start }, { from.x + way.x * end, from.y + way.y * end }, IM_COL32_WHITE) : void();
            }
        }
    }

    Dot PixelWindow::Spread::find(ImVec2 place) const
    {
        CORE_ASSERT(zoom > 0.0f);
        return { (int)std::floor((place.x - corner.x) / zoom), (int)std::floor((place.y - corner.y) / zoom) };
    }

    void PixelWindow::updatePictures(const Drawings::Drawing& drawing, float dt)
    {
        const Artwork::Picture& picture = drawing.artwork.getPicture();
        const int count = (int)picture.frames.size();
        const Artwork::Picture::Tag move = findShownMove(drawing.artwork);
        const int moving = findFrame(picture, move, mSeconds);
        const int frame = mIsPlaying ? moving : drawing.artwork.getFrame();
        Sight& sight = getSight(drawing);
        const int version = drawing.artwork.getVersion();
        const bool isAroundOld = sight.around != version && !mStroke.has_value(); // While a line is drawn only the frame itself has to keep up
        CORE_ASSERT(dt >= 0.0f);
        if (sight.version != version || sight.frame != frame)
        {
            const bool isPart = sight.frame == frame && sight.mixed.getWidth() == picture.width && sight.mixed.getHeight() == picture.height;
            sight.mixed = isPart ? std::move(sight.mixed) : engine::Image(picture.width, picture.height, engine::BLANK);
            picture.mixPart(sight.mixed, (std::size_t)frame, isPart ? drawing.artwork.findChanged(sight.version) : Artwork::Picture::Part{ 0, 0, picture.width, picture.height }, true);
            show(sight.picture, sight.mixed);
        }
        if ((isAroundOld || sight.frame != frame) && mHasGhosts && count > 1 && !mIsPlaying)
        {
            const bool isIn = frame >= move.from && frame <= move.to && move.to > move.from; // A walk's first frame follows its last
            const int before = isIn && frame == move.from ? move.to : (frame + count - 1) % count;
            const int after = isIn && frame == move.to ? move.from : (frame + 1) % count;
            show(sight.before, makeGhost(picture.mix((std::size_t)before), BEFORE));
            show(sight.after, makeGhost(picture.mix((std::size_t)after), AFTER));
        }
        if ((isAroundOld || sight.moving != moving) && count > 1)
        {
            show(sight.small, picture.mix((std::size_t)moving));
        }
        updateTiles(drawing, sight, isAroundOld || sight.frame != frame);
        sight.around = isAroundOld ? version : sight.around;
        sight.version = version;
        sight.frame = frame;
        sight.moving = moving;
        CORE_ASSERT(moving < count);
    }

    PixelWindow::Spread PixelWindow::findSpread(const Drawings::Drawing& drawing, ImVec2 low, ImVec2 size)
    {
        constexpr float SHARE = 0.86f; // Of the room there is, to begin with
        const Artwork::Picture& picture = drawing.artwork.getPicture();
        Sight& sight = getSight(drawing);
        CORE_ASSERT(picture.width > 0 && picture.height > 0);
        if (sight.zoom <= 0.0f)
        {
            const float fitting = std::min(size.x / (float)picture.width, size.y / (float)picture.height) * SHARE;
            sight.zoom = std::clamp(fitting >= 1.0f ? std::floor(fitting) : fitting, LEAST_ZOOM, MOST_ZOOM);
            sight.middle = { (float)picture.width * 0.5f, (float)picture.height * 0.5f };
        }
        const ImVec2 corner = { std::floor(low.x + size.x * 0.5f - sight.middle.x * sight.zoom), std::floor(low.y + size.y * 0.5f - sight.middle.y * sight.zoom) };
        CORE_ASSERT(sight.zoom > 0.0f);
        return { .corner = corner, .low = low, .high = { low.x + size.x, low.y + size.y }, .zoom = sight.zoom };
    }

    void PixelWindow::lookAround(Sight& sight, const Spread& spread)
    {
        const ImGuiIO& io = ImGui::GetIO();
        const bool isPulled = ImGui::IsMouseDragging(ImGuiMouseButton_Middle, 0.0f) || (ImGui::IsKeyDown(ImGuiKey_Space) && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0.0f));
        CORE_ASSERT(sight.zoom > 0.0f);
        if (ImGui::IsItemActive() && isPulled)
        {
            sight.middle = { sight.middle.x - io.MouseDelta.x / sight.zoom, sight.middle.y - io.MouseDelta.y / sight.zoom };
        }
        if (!ImGui::IsItemHovered() || io.MouseWheel == 0.0f)
        {
            return;
        }
        // What's under the mouse stays there. Whole steps keep every pixel the same size.
        const float step = sight.zoom >= 4.0f ? std::max(1.0f, std::floor(sight.zoom * 0.25f)) : sight.zoom >= 1.0f ? 1.0f : sight.zoom * 0.5f;
        const float wanted = io.MouseWheel > 0.0f ? sight.zoom + step : sight.zoom > 1.0f ? sight.zoom - step : sight.zoom * 0.5f;
        const float zoom = std::clamp(wanted, LEAST_ZOOM, MOST_ZOOM);
        const engine::Vector2 under = { (io.MousePos.x - spread.corner.x) / spread.zoom, (io.MousePos.y - spread.corner.y) / spread.zoom };
        const ImVec2 middle = { (spread.low.x + spread.high.x) * 0.5f, (spread.low.y + spread.high.y) * 0.5f };
        sight.zoom = zoom;
        sight.middle = { under.x - (io.MousePos.x - middle.x) / zoom, under.y - (io.MousePos.y - middle.y) / zoom };
        CORE_ASSERT(sight.zoom >= LEAST_ZOOM);
    }

    void PixelWindow::drawPictures(const Artwork& artwork, const Sight& sight, const Spread& spread) const
    {
        constexpr float SQUARE = 8.0f; // Of the drawing's pixels, at least
        const Artwork::Picture& picture = artwork.getPicture();
        const ImVec2 low = spread.show({ 0, 0 });
        const ImVec2 high = spread.show({ picture.width, picture.height });
        ImDrawList& list = *ImGui::GetWindowDrawList();
        list.AddRectFilled(spread.low, spread.high, IM_COL32(28, 29, 32, 255));
        list.PushClipRect(low, high, true);
        list.AddRectFilled(low, high, IM_COL32(58, 60, 65, 255));
        const float side = std::max(SQUARE * spread.zoom, 12.0f);
        const int first = std::max(0, (int)((spread.low.y - low.y) / side));
        const int start = std::max(0, (int)((spread.low.x - low.x) / side));
        for (int row = first; low.y + (float)row * side < std::min(high.y, spread.high.y); row++)
        {
            for (int column = start + (row + start) % 2; low.x + (float)column * side < std::min(high.x, spread.high.x); column += 2)
            {
                const ImVec2 corner = { low.x + (float)column * side, low.y + (float)row * side };
                list.AddRectFilled(corner, { corner.x + side, corner.y + side }, IM_COL32(68, 70, 76, 255));
            }
        }
        if (mHasGhosts && !mIsPlaying && picture.frames.size() > 1)
        {
            drawPicture(sight.before, low, high, IM_COL32(255, 255, 255, 80));
            picture.frames.size() > 2 ? drawPicture(sight.after, low, high, IM_COL32(255, 255, 255, 55)) : void();
        }
        drawPicture(sight.picture, low, high, IM_COL32_WHITE);
        list.PopClipRect();
        CORE_ASSERT(high.x > low.x);
        CORE_ASSERT(high.y > low.y);
    }

    void PixelWindow::drawGuides(const Artwork& artwork, const Spread& spread) const
    {
        constexpr float CLOSE = 8.0f; // From this near on, there's a line round every pixel
        const Artwork::Picture& picture = artwork.getPicture();
        const ImVec2 low = spread.show({ 0, 0 });
        const ImVec2 high = spread.show({ picture.width, picture.height });
        ImDrawList& list = *ImGui::GetWindowDrawList();
        CORE_ASSERT(spread.zoom > 0.0f);
        if (mHasGrid && spread.zoom >= CLOSE)
        {
            const Dot first = spread.find(spread.low);
            const Dot last = spread.find(spread.high);
            for (int x = std::max(1, first.x); x < std::min(picture.width, last.x + 1); x++)
            {
                list.AddLine({ spread.show({ x, 0 }).x, low.y }, { spread.show({ x, 0 }).x, high.y }, IM_COL32(0, 0, 0, 34));
            }
            for (int y = std::max(1, first.y); y < std::min(picture.height, last.y + 1); y++)
            {
                list.AddLine({ low.x, spread.show({ 0, y }).y }, { high.x, spread.show({ 0, y }).y }, IM_COL32(0, 0, 0, 34));
            }
        }
        list.AddRect({ low.x - 1.0f, low.y - 1.0f }, { high.x + 1.0f, high.y + 1.0f }, IM_COL32(12, 12, 14, 255));
        const ImVec2 middle = { (low.x + high.x) * 0.5f, (low.y + high.y) * 0.5f };
        const bool isDrawn = mTool == Tool::PENCIL || mTool == Tool::ERASER || mTool == Tool::LINE || mTool == Tool::BOX || mTool == Tool::OVAL;
        mIsMirroredAcross && isDrawn ? list.AddLine({ middle.x, low.y - 10.0f }, { middle.x, high.y + 10.0f }, IM_COL32(90, 170, 255, 200)) : void();
        mIsMirroredDown && isDrawn ? list.AddLine({ low.x - 10.0f, middle.y }, { high.x + 10.0f, middle.y }, IM_COL32(90, 170, 255, 200)) : void();
        CORE_ASSERT(low.x < high.x);
    }

    void PixelWindow::drawSelected(const Artwork& artwork, const Spread& spread) const
    {
        const bool isBoxed = mStroke.has_value() && mStroke->tool == Tool::SELECT && !mStroke->isMovingSelected && mStroke->path.size() > 1;
        if (isBoxed)
        {
            const Dot from = mStroke->path.front();
            const Dot to = mStroke->path.back();
            const ImVec2 low = spread.show({ std::min(from.x, to.x), std::min(from.y, to.y) });
            const ImVec2 high = spread.show({ std::max(from.x, to.x) + 1, std::max(from.y, to.y) + 1 });
            drawDashed(low, { high.x, low.y });
            drawDashed({ low.x, high.y }, high);
            drawDashed(low, { low.x, high.y });
            drawDashed({ high.x, low.y }, high);
        }
        const Mask& mask = artwork.getSelected();
        CORE_ASSERT(mask.width == artwork.getPicture().width);
        if (mask.isIn.empty())
        {
            return;
        }
        // Each edge as one line, however many pixels long it is
        for (int y = 0; y <= mask.height; y++)
        {
            for (int x = 0; x < mask.width; x++)
            {
                const int from = x;
                x += mask.has(x, y) != mask.has(x, y - 1) ? 1 : 0;
                // Bounded: by how wide the drawing is
                while (x > from && x < mask.width && mask.has(x, y) != mask.has(x, y - 1))
                {
                    x++;
                }
                x > from ? drawDashed(spread.show({ from, y }), spread.show({ x, y })) : void();
            }
        }
        for (int x = 0; x <= mask.width; x++)
        {
            for (int y = 0; y < mask.height; y++)
            {
                const int from = y;
                y += mask.has(x, y) != mask.has(x - 1, y) ? 1 : 0;
                // Bounded: by how high the drawing is
                while (y > from && y < mask.height && mask.has(x, y) != mask.has(x - 1, y))
                {
                    y++;
                }
                y > from ? drawDashed(spread.show({ x, from }), spread.show({ x, y })) : void();
            }
        }
        CORE_ASSERT(mask.height == artwork.getPicture().height);
    }

    bool PixelWindow::isPicking() const
    {
        const bool isSelecting = mTool == Tool::SELECT || mTool == Tool::WAND; // Where it takes away instead
        return mTool == Tool::PICK || (ImGui::GetIO().KeyAlt && !isSelecting);
    }

    void PixelWindow::drawBrush(const Artwork& artwork, const Spread& spread) const
    {
        const bool isBrush = mTool == Tool::PENCIL || mTool == Tool::ERASER || mTool == Tool::LINE;
        if (!mPointed.has_value() || mStroke.has_value() || isPicking() || !isBrush)
        {
            return;
        }
        const int back = (mSize - 1) / 2;
        const Dot corner = { mPointed->x - back, mPointed->y - back };
        const ImVec2 low = spread.show(corner);
        const ImVec2 high = spread.show({ corner.x + mSize, corner.y + mSize });
        ImDrawList& list = *ImGui::GetWindowDrawList();
        CORE_ASSERT(artwork.getPicture().width > 0);
        mTool != Tool::ERASER && mFront.a > 0 && mSize == 1 ? list.AddRectFilled(low, high, IM_COL32(mFront.r, mFront.g, mFront.b, 255)) : void();
        list.AddRect(low, high, IM_COL32(0, 0, 0, 200));
        list.AddRect({ low.x - 1.0f, low.y - 1.0f }, { high.x + 1.0f, high.y + 1.0f }, IM_COL32(255, 255, 255, 200));
        CORE_ASSERT(low.x < high.x);
    }

    void PixelWindow::drawCanvas(Drawings::Drawing& drawing)
    {
        Artwork& artwork = drawing.artwork;
        const ImVec2 low = ImGui::GetCursorScreenPos();
        const ImVec2 room = ImGui::GetContentRegionAvail();
        const ImVec2 size = { std::max(room.x, 1.0f), std::max(room.y, 1.0f) };
        ImGui::InvisibleButton("##drawn", size, ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight | ImGuiButtonFlags_MouseButtonMiddle);
        const bool isHovered = ImGui::IsItemHovered();
        const bool isPressed = ImGui::IsItemActivated();
        const bool isHeld = ImGui::IsItemActive();
        lookAround(getSight(drawing), findSpread(drawing, low, size));
        const Spread spread = findSpread(drawing, low, size); // As it's looked at from now on
        const bool isLooking = ImGui::IsKeyDown(ImGuiKey_Space) || ImGui::IsMouseDown(ImGuiMouseButton_Middle);
        const Dot dot = spread.find(ImGui::GetMousePos());
        mPointed = isHovered ? std::optional(dot) : std::nullopt;
        if (isPressed && !isLooking)
        {
            mIsPlaying = false;
            beginStroke(artwork, dot);
        }
        else if (isHeld && mStroke.has_value() && dot != mStroke->path.back())
        {
            mStroke->path.push_back(dot);
            continueStroke(artwork, dot);
        }
        if (!isHeld && mStroke.has_value())
        {
            endStroke(artwork);
        }
        ImGui::PushClipRect(spread.low, spread.high, true);
        drawPictures(artwork, getSight(drawing), spread);
        drawGuides(artwork, spread);
        const std::optional<TileGrid> tiles = findTiles(drawing);
        tiles.has_value() ? drawTileLines(*tiles, spread) : void();
        drawSelected(artwork, spread);
        drawBrush(artwork, spread);
        if (mToldFor > 0.0f)
        {
            const ImVec2 text = ImGui::CalcTextSize(mTold.c_str(), nullptr, false, size.x - 40.0f);
            const ImVec2 at = { low.x + (size.x - text.x) * 0.5f, low.y + 14.0f };
            ImGui::GetWindowDrawList()->AddRectFilled({ at.x - 10.0f, at.y - 5.0f }, { at.x + text.x + 10.0f, at.y + text.y + 5.0f }, IM_COL32(20, 21, 24, 235), 5.0f);
            ImGui::GetWindowDrawList()->AddText(nullptr, 0.0f, at, IM_COL32_WHITE, mTold.c_str(), nullptr, size.x - 40.0f);
        }
        ImGui::PopClipRect();
        isHovered && !isLooking ? ImGui::SetMouseCursor(mTool == Tool::MOVE ? ImGuiMouseCursor_ResizeAll : ImGuiMouseCursor_Arrow) : void();
        CORE_ASSERT(spread.zoom > 0.0f);
        CORE_ASSERT(size.x > 0.0f);
    }

    Brush PixelWindow::getBrush(bool isOther, bool isErased) const
    {
        CORE_ASSERT(mSize > 0 && mSize <= LARGEST_BRUSH);
        return { .color = isErased ? engine::BLANK : isOther ? mBack : mFront, .size = mSize, .isRound = mIsRound, .isMirroredAcross = mIsMirroredAcross, .isMirroredDown = mIsMirroredDown };
    }

    void PixelWindow::pickColor(const Artwork& artwork, Dot dot, bool isOther)
    {
        const Artwork::Picture& picture = artwork.getPicture();
        const bool isInside = dot.x >= 0 && dot.y >= 0 && dot.x < picture.width && dot.y < picture.height;
        CORE_ASSERT(picture.width > 0);
        if (isInside)
        {
            takeColor(artwork.getColor(dot), isOther);
        }
    }

    void PixelWindow::beginStroke(Artwork& artwork, Dot dot)
    {
        const bool isOther = ImGui::IsMouseDown(ImGuiMouseButton_Right);
        const bool isOn = artwork.getSelected().has(dot.x, dot.y);
        const bool isChanged = ImGui::GetIO().KeyShift || ImGui::GetIO().KeyAlt;
        Stroke& stroke = mStroke.emplace(Stroke{ .tool = isPicking() ? Tool::PICK : mTool, .path = { dot }, .isOther = isOther });
        stroke.isMovingSelected = mTool == Tool::MOVE || (mTool == Tool::SELECT && isOn && !isChanged);
        if (mTool == Tool::PENCIL && ImGui::GetIO().KeyShift && mLast.has_value())
        {
            stroke.path = { *mLast, dot };
        }
        if (stroke.tool == Tool::FILL)
        {
            const Artwork::Done filled = artwork.showFill(artwork.findAlike(dot, mIsJoined), isOther ? mBack : mFront);
            filled.isOk() ? artwork.keep("Fill") : tell(filled);
        }
        if (stroke.tool == Tool::WAND)
        {
            const Artwork::Selecting how = ImGui::GetIO().KeyShift ? Artwork::Selecting::MORE : ImGui::GetIO().KeyAlt ? Artwork::Selecting::LESS : Artwork::Selecting::ONLY;
            artwork.select(artwork.findAlike(dot, mIsJoined), how);
        }
        CORE_ASSERT(!stroke.path.empty());
        continueStroke(artwork, dot);
    }

    void PixelWindow::continueStroke(Artwork& artwork, Dot dot)
    {
        Stroke& stroke = *mStroke;
        const Dot from = stroke.path.front();
        const bool isShift = ImGui::GetIO().KeyShift;
        std::vector<Dot> dots;
        CORE_ASSERT(!stroke.path.empty());
        if (stroke.tool == Tool::PICK)
        {
            pickColor(artwork, dot, stroke.isOther);
            return;
        }
        if (stroke.isMovingSelected)
        {
            const Artwork::Done moved = stroke.path.size() > 1 ? artwork.showMoved(dot.x - from.x, dot.y - from.y) : Artwork::Done(true);
            stroke.isRefused = !moved.isOk();
            tell(moved);
            return;
        }
        switch (stroke.tool)
        {
        case Tool::PENCIL:
        case Tool::ERASER:
            dots = followPath(stroke.path, mHasCleanCorners && mSize == 1 && stroke.tool == Tool::PENCIL);
            break;
        case Tool::LINE:
            dots = drawLine(from, isShift ? makeStraight(from, dot) : dot);
            break;
        case Tool::BOX:
            dots = drawBox(from, isShift ? makeEven(from, dot) : dot, mIsFilled);
            break;
        case Tool::OVAL:
            dots = drawOval(from, isShift ? makeEven(from, dot) : dot, mIsFilled);
            break;
        default:
            return; // Those are done with a click, or once it's let go of
        }
        const Artwork::Done shown = artwork.showStroke(dots, getBrush(stroke.isOther, stroke.tool == Tool::ERASER));
        stroke.isRefused = !shown.isOk();
        tell(shown);
        CORE_ASSERT(!dots.empty());
    }

    void PixelWindow::endStroke(Artwork& artwork)
    {
        const Stroke stroke = std::move(*mStroke);
        mStroke.reset();
        CORE_ASSERT(!stroke.path.empty());
        if (stroke.isRefused)
        {
            return;
        }
        if (stroke.isMovingSelected)
        {
            stroke.path.size() > 1 && stroke.path.back() != stroke.path.front() ? artwork.keep("Move") : artwork.drop();
            return;
        }
        if (stroke.tool == Tool::SELECT)
        {
            Mask mask = { .width = artwork.getPicture().width, .height = artwork.getPicture().height };
            const std::vector<Dot> dots = stroke.path.size() > 1 ? drawBox(stroke.path.front(), stroke.path.back(), true) : std::vector<Dot>(); // A click selects nothing
            std::for_each(dots.begin(), dots.end(), [&mask](const Dot& dot) { mask.add(dot.x, dot.y); });
            artwork.select(mask, ImGui::GetIO().KeyShift ? Artwork::Selecting::MORE : ImGui::GetIO().KeyAlt ? Artwork::Selecting::LESS : Artwork::Selecting::ONLY);
            return;
        }
        const bool isDrawn = stroke.tool == Tool::PENCIL || stroke.tool == Tool::ERASER || stroke.tool == Tool::LINE || stroke.tool == Tool::BOX || stroke.tool == Tool::OVAL;
        if (isDrawn)
        {
            mLast = stroke.path.back();
            artwork.keep(stroke.tool == Tool::ERASER ? "Rub Out" : TOOLS[(std::size_t)stroke.tool].pLabel);
        }
        CORE_ASSERT(!mStroke.has_value());
    }
}
