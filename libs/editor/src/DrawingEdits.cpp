#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <map>
#include <optional>
#include <utility>

#include <core/Assert.h>

#include "PixelWindow.h"
#include "editor/Editor.h"

// Commands that change the drawing in front: painting on it, and its layers, frames, moves and colours
namespace editor
{
    using Outcome = core::Result<core::Data>;
    using Picture = Artwork::Picture;
    using Layer = Picture::Layer;
    using Done = Artwork::Done;
    using Kind = Argument::Kind;

    namespace
    {
        const Argument IN = { "in", "the drawing's file, or the one in front unless given", false };
        const Argument LAYER = { "layer", "the name of the one to do it on, or the one that's chosen unless given", false };
        const Argument FRAME = { "frame", "counted from 1, or the one that's chosen unless given", false, Kind::WHOLE };

        // Such as "1,1 4,2", and nothing at all when it isn't that
        std::vector<Dot> readDots(const std::string& text)
        {
            std::vector<Dot> dots;
            const char* pAt = text.c_str();
            // Bounded: each pass goes past at least one number, or ends it
            while (*pAt != '\0')
            {
                char* pEnd = nullptr;
                const long x = std::strtol(pAt, &pEnd, 10);
                if (pEnd == pAt || (*pEnd != ',' && *pEnd != 'x'))
                {
                    return {};
                }
                const char* pSecond = pEnd + 1;
                const long y = std::strtol(pSecond, &pEnd, 10);
                if (pEnd == pSecond || (*pEnd != ' ' && *pEnd != '\0'))
                {
                    return {};
                }
                dots.push_back({ (int)x, (int)y });
                pAt = *pEnd == ' ' ? pEnd + 1 : pEnd;
                CORE_ASSERT(pAt <= text.c_str() + text.size());
            }
            CORE_ASSERT(dots.size() <= text.size());
            return dots;
        }

        core::Result<engine::Color> readColor(const std::string& text)
        {
            const std::optional<engine::Color> color = text == "none" ? std::optional(engine::BLANK) : engine::parseColor(text);
            CORE_ASSERT(text != "none" || color.has_value());
            return color.has_value() ? core::Result<engine::Color>(*color) : core::Result<engine::Color>::failure("a colour is such as #ff8800, or none to rub out");
        }

        // Goes to the layer and frame that a command names
        Done chooseNamed(Artwork& artwork, const core::Data& given)
        {
            const Picture& picture = artwork.getPicture();
            const std::string name = given.get("layer").getText();
            const auto it = std::find_if(picture.layers.begin(), picture.layers.end(), [&name](const Layer& layer) { return layer.name == name; });
            if (!name.empty() && it == picture.layers.end())
            {
                return Done::failure("it has no layer called " + name + "; \"drawing list\" names them");
            }
            const std::int64_t frame = given.get("frame").getWhole(artwork.getFrame() + 1);
            if (frame < 1 || frame > (std::int64_t)picture.frames.size())
            {
                return Done::failure("it has frames 1 to " + std::to_string(picture.frames.size()));
            }
            artwork.choose(name.empty() ? artwork.getLayer() : (int)(it - picture.layers.begin()), (int)frame - 1);
            CORE_ASSERT(artwork.getFrame() == (int)frame - 1);
            return true;
        }

        std::vector<Dot> findShape(const std::string& what, const std::vector<Dot>& at, bool isFilled)
        {
            CORE_ASSERT(!at.empty());
            const bool isTwo = at.size() == 2;
            return what == "line" ? followPath(at, false) : what == "box" && isTwo ? drawBox(at[0], at[1], isFilled) : what == "oval" && isTwo ? drawOval(at[0], at[1], isFilled) : what == "dots" ? at : std::vector<Dot>();
        }

        Done paint(Artwork& artwork, const core::Data& given)
        {
            const std::string what = given.get("what").getText();
            const std::vector<Dot> at = readDots(given.get("at").getText());
            const core::Result<engine::Color> color = readColor(given.get("color").getText());
            const std::int64_t size = given.get("size").getWhole(1);
            const std::string mirror = given.get("mirror").getText();
            if (at.empty() || !color.isOk() || size < 1 || size > PixelWindow::LARGEST_BRUSH)
            {
                return Done::failure(at.empty() ? "a place is two numbers, such as 3,4, and several have spaces between them" : !color.isOk() ? color.getError() : "a brush is from 1 to " + std::to_string(PixelWindow::LARGEST_BRUSH) + " pixels across");
            }
            if (what == "fill")
            {
                const Mask alike = artwork.findAlike(at.front(), !given.get("anywhere").getFlag());
                const Done filled = artwork.showFill(alike, color.getValue());
                filled.isOk() ? artwork.keep("Fill") : void();
                return filled;
            }
            const std::vector<Dot> dots = findShape(what, at, given.get("filled").getFlag());
            if (dots.empty())
            {
                return Done::failure("a " + what + " needs two places: its corners");
            }
            const Brush brush = { .color = color.getValue(), .size = (int)size, .isRound = given.get("round").getFlag(), .isMirroredAcross = mirror == "across" || mirror == "both", .isMirroredDown = mirror == "down" || mirror == "both" };
            const Done drawn = artwork.showStroke(dots, brush);
            drawn.isOk() ? artwork.keep(color.getValue().a == 0 ? "Rub Out" : "Draw") : void();
            CORE_ASSERT(drawn.isOk() || !drawn.getError().empty());
            return drawn;
        }

        // As "drawing show" gives it: rows of letters, and what each of them stands for
        Done writeRows(Artwork& artwork, const core::Data& given)
        {
            const std::vector<Dot> at = readDots(given.get("at").getText("0,0"));
            const std::string rows = given.get("rows").getText();
            const std::string colors = given.get("colors").getText();
            std::map<char, engine::Color> meanings = { { '.', engine::BLANK } };
            for (std::size_t i = 0; i < colors.size(); i = std::min(colors.find(',', i), colors.size() - 1) + 1)
            {
                const std::size_t end = std::min(colors.find(',', i), colors.size());
                const core::Result<engine::Color> color = i + 2 < end && colors[i + 1] == '=' ? readColor(colors.substr(i + 2, end - i - 2)) : core::Result<engine::Color>::failure("colours are such as a=#ff8800,b=#202020");
                if (!color.isOk())
                {
                    return Done::failure(color.getError());
                }
                meanings[colors[i]] = color.getValue();
            }
            const int width = (int)std::min(rows.find('/'), rows.size());
            const int height = (int)std::count(rows.begin(), rows.end(), '/') + 1;
            if (at.size() != 1 || width == 0 || rows.size() != (std::size_t)(width + 1) * (std::size_t)height - 1)
            {
                return Done::failure(at.size() != 1 ? "it goes at one place, such as 0,0" : "every row has to be as long as the first, with / between them");
            }
            engine::Image picture(width, height, engine::BLANK);
            for (int i = 0; i < width * height; i++)
            {
                const char letter = rows[(std::size_t)(i / width) * (std::size_t)(width + 1) + (std::size_t)(i % width)];
                if (!meanings.contains(letter))
                {
                    return Done::failure(std::string("there's no colour for ") + letter);
                }
                picture.setPixel(i % width, i / width, meanings.at(letter));
            }
            const Done pasted = artwork.paste(picture, at.front());
            pasted.isOk() ? artwork.select({ .width = artwork.getPicture().width, .height = artwork.getPicture().height }) : void();
            CORE_ASSERT(!picture.isEmpty());
            return pasted;
        }

        Done selectBy(Artwork& artwork, const core::Data& given)
        {
            const std::string how = given.get("what").getText();
            const std::vector<Dot> at = readDots(given.get("at").getText());
            Mask mask = { .width = artwork.getPicture().width, .height = artwork.getPicture().height };
            if ((how == "box" && at.size() != 2) || (how == "alike" && at.size() != 1))
            {
                return Done::failure(how == "box" ? "a box needs two places: its corners" : "it needs the place of a pixel, such as 3,4");
            }
            if (how == "box")
            {
                const std::vector<Dot> dots = drawBox(at[0], at[1], true);
                std::for_each(dots.begin(), dots.end(), [&mask](const Dot& dot) { mask.add(dot.x, dot.y); });
            }
            mask = how == "alike" ? artwork.findAlike(at.front(), !given.get("anywhere").getFlag()) : mask;
            how == "all" ? artwork.selectAll() : how == "others" ? artwork.selectOthers() : artwork.select(mask);
            CORE_ASSERT(mask.width > 0);
            return true;
        }

        Done changeLayer(Artwork& artwork, const core::Data& given)
        {
            const std::string what = given.get("what").getText();
            const std::string name = given.get("name").getText();
            const int layer = artwork.getLayer();
            if (what == "rename" && name.empty())
            {
                return Done::failure("it needs --name");
            }
            if (what == "remove" || what == "up" || what == "down" || what == "join")
            {
                return what == "remove" ? artwork.removeLayer() : what == "join" ? artwork.joinLayer() : artwork.moveLayer(what == "up");
            }
            const Layer& chosen = artwork.getChosenLayer();
            const int strength = (int)given.get("strength").getWhole(chosen.strength);
            const std::map<std::string, std::function<void()>> ways = {
                { "add", [&artwork, &name]() { artwork.addLayer(name); } },
                { "copy", [&artwork]() { artwork.copyLayer(); } },
                { "rename", [&artwork, layer, &name]() { artwork.renameLayer(layer, name); } },
                { "show", [&artwork, layer]() { artwork.setLayerFlag(layer, Layer::SHOWN, true); } },
                { "hide", [&artwork, layer]() { artwork.setLayerFlag(layer, Layer::SHOWN, false); } },
                { "unlock", [&artwork, layer]() { artwork.setLayerFlag(layer, Layer::CHANGEABLE, true); } },
                { "lock", [&artwork, layer]() { artwork.setLayerFlag(layer, Layer::CHANGEABLE, false); } },
                { "fade", [&artwork, layer, strength]() { artwork.setLayerLook(layer, strength, artwork.getChosenLayer().mixing); } },
            };
            if (ways.contains(what))
            {
                ways.at(what)();
            }
            CORE_ASSERT(ways.contains(what));
            return true;
        }

        Done changeFrame(Artwork& artwork, const core::Data& given)
        {
            const std::string what = given.get("what").getText();
            const int frame = artwork.getFrame();
            const std::int64_t to = given.get("to").getWhole(frame + 1);
            const std::int64_t time = given.get("time").getWhole(0);
            const int last = (int)to - 1;
            if (last < 0 || last >= (int)artwork.getPicture().frames.size() || (what == "time" && time < 1) || (what != "move" && last < frame))
            {
                return Done::failure(what == "time" && time < 1 ? "it needs --time, in thousandths of a second" : "it has frames 1 to " + std::to_string(artwork.getPicture().frames.size()) + ", and --to comes after --frame");
            }
            if (what == "time")
            {
                artwork.setMilliseconds(frame, last, (int)time);
                return true;
            }
            CORE_ASSERT(frame >= 0);
            return what == "move" ? artwork.moveFrame(frame, last) : what == "remove" ? artwork.removeFrames(frame, last) : what == "link" ? artwork.linkCel(frame, last) : what == "unlink" ? artwork.unlinkCel() : artwork.addFrame(what == "copy");
        }

        Done changeMove(Artwork& artwork, const core::Data& given)
        {
            const std::string what = given.get("what").getText();
            const std::string name = given.get("name").getText();
            const int move = artwork.findMove(name);
            if (what != "add" && move < 0)
            {
                return Done::failure("it has no move called " + name + "; \"drawing list\" names them");
            }
            if (what == "remove")
            {
                artwork.removeMove((std::size_t)move);
                return true;
            }
            Picture::Tag tag = what == "add" ? Picture::Tag{ .name = name, .from = artwork.getFrame(), .to = artwork.getFrame() } : artwork.getPicture().tags[(std::size_t)move];
            tag.name = given.get("rename").getText(tag.name);
            tag.from = (int)given.get("from").getWhole(tag.from + 1) - 1;
            tag.to = (int)given.get("to").getWhole(tag.to + 1) - 1;
            tag.repeats = given.has("once") ? (given.get("once").getFlag() ? 1 : 0) : tag.repeats;
            const std::string direction = given.get("direction").getText(std::string(PixelWindow::DIRECTIONS[(std::size_t)tag.direction].name));
            const auto it = std::find_if(PixelWindow::DIRECTIONS.begin(), PixelWindow::DIRECTIONS.end(), [&direction](const PixelWindow::DirectionLabel& label) { return label.name == direction; });
            CORE_ASSERT(it != PixelWindow::DIRECTIONS.end());
            tag.direction = (Picture::Tag::Direction)(it - PixelWindow::DIRECTIONS.begin());
            if (what != "add")
            {
                return artwork.changeMove((std::size_t)move, tag);
            }
            const Done added = artwork.addMove(name, tag.from, tag.to, tag.direction, tag.repeats);
            CORE_ASSERT(!added.isOk() || artwork.findMove(name) >= 0);
            return added;
        }

        Done changeSize(Artwork& artwork, const core::Data& given)
        {
            const std::vector<Dot> size = readDots(given.get("size").getText());
            const std::string keeps = given.get("keep").getText("middle");
            const auto has = [&keeps](std::string_view side) { return keeps.find(side) != std::string::npos; };
            if (size.size() != 1)
            {
                return Done::failure("a size is two numbers, such as 32x32");
            }
            const Artwork::Anchor anchor = { .x = has("left") ? 0 : has("right") ? 2 : 1, .y = has("top") ? 0 : has("bottom") ? 2 : 1 };
            CORE_ASSERT(anchor.x <= 2 && anchor.y <= 2);
            return given.get("stretch").getFlag() ? artwork.stretch(size.front().x, size.front().y) : artwork.setSize(size.front().x, size.front().y, anchor);
        }

        Done turn(Artwork& artwork, const core::Data& given)
        {
            const std::string how = given.get("how").getText();
            const Turn turned = how == "across" ? Turn::FLIP_ACROSS : how == "down" ? Turn::FLIP_DOWN : how == "right" ? Turn::RIGHT : Turn::LEFT;
            CORE_ASSERT(!how.empty());
            return given.get("all").getFlag() ? artwork.turnAll(turned) : artwork.turn(turned);
        }

        Done nudge(Artwork& artwork, const core::Data& given)
        {
            const std::vector<Dot> by = readDots(given.get("by").getText());
            if (by.size() != 1)
            {
                return Done::failure("it goes by two numbers, such as 2,-1");
            }
            const Done moved = artwork.showMoved(by.front().x, by.front().y);
            moved.isOk() ? artwork.keep("Move") : void();
            CORE_ASSERT(moved.isOk() || !moved.getError().empty());
            return moved;
        }

        Done recolor(Artwork& artwork, const core::Data& given)
        {
            const core::Result<engine::Color> from = readColor(given.get("from").getText());
            const core::Result<engine::Color> to = readColor(given.get("to").getText());
            if (!from.isOk() || !to.isOk())
            {
                return Done::failure(from.isOk() ? to.getError() : from.getError());
            }
            const std::size_t count = artwork.recolor(from.getValue(), to.getValue());
            CORE_ASSERT(count == 0 || artwork.canUndo());
            return count > 0 ? Done(true) : Done::failure("nothing in it has that colour");
        }

        // Has the palette be some colours, or gives those it has
        core::Data describePalette(const Artwork& artwork)
        {
            core::Data list = core::Data::makeList();
            std::for_each(artwork.getPalette().begin(), artwork.getPalette().end(), [&list](const Picture::PaletteColor& each) { list.add(engine::writeColor(each.color)); });
            CORE_ASSERT(list.getCount() == artwork.getPalette().size());
            return list;
        }
    }

    Outcome Editor::changePalette(const core::Data& given)
    {
        const core::Result<Drawings::Drawing*> found = findDrawing(given);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        const std::string text = given.get("colors").getText();
        std::vector<Picture::PaletteColor> palette;
        std::size_t at = 0;
        // Bounded: each pass reads up to one more comma
        while (at < text.size())
        {
            const std::size_t end = std::min(text.find(',', at), text.size());
            const core::Result<engine::Color> color = readColor(text.substr(at, end - at));
            if (!color.isOk())
            {
                return Outcome::failure(color.getError());
            }
            palette.push_back({ color.getValue() });
            at = end + 1;
        }
        CORE_ASSERT(palette.empty() == text.empty());
        palette.empty() ? void() : found.getValue()->artwork.setPalette(palette);
        return describePalette(found.getValue()->artwork);
    }

    std::function<Outcome(const core::Data&)> Editor::runOnDrawing(const DrawingChange& change)
    {
        CORE_ASSERT(change != nullptr);
        return [this, change](const core::Data& given) -> Outcome
        {
            const auto act = [&change, &given](Artwork& artwork) -> Done
            {
                const Done chosen = chooseNamed(artwork, given);
                return chosen.isOk() ? change(artwork, given) : chosen;
            };
            return changeDrawing(given, act);
        };
    }

    void Editor::addLayerCommands()
    {
        const auto hasDrawing = [this]() { return mDrawings.getShown() != nullptr; };
        std::vector<std::string> directions;
        std::for_each(PixelWindow::DIRECTIONS.begin(), PixelWindow::DIRECTIONS.end(), [&directions](const PixelWindow::DirectionLabel& label) { directions.emplace_back(label.name); });
        mCommands.add({ .name = "drawing layer",
                        .help = "Adds a layer over the one that's chosen, or does something with it",
                        .run = runOnDrawing(changeLayer),
                        .arguments = { { "what", "what to do", true, Kind::TEXT, { "add", "copy", "remove", "rename", "up", "down", "join", "show", "hide", "lock", "unlock", "fade" } }, { "name", "for one that's added or renamed", false }, LAYER, { "strength", "for fade: from 0 for unseen to 255 for solid", false, Kind::WHOLE }, IN },
                        .canRun = hasDrawing });
        mCommands.add({ .name = "drawing frame",
                        .help = "Adds an empty frame after the one that's chosen, or does something with it",
                        .run = runOnDrawing(changeFrame),
                        .arguments = { { "what", "what to do; link has those up to --to change along with it, on one layer", true, Kind::TEXT, { "add", "copy", "remove", "move", "link", "unlink", "time" } }, FRAME, { "to", "the last of several, or where it's moved to", false, Kind::WHOLE }, { "time", "how long it's shown, in thousandths of a second", false, Kind::WHOLE }, LAYER, IN },
                        .canRun = hasDrawing });
        mCommands.add({ .name = "drawing move",
                        .help = "Gives some frames a name, such as walk, which the game plays them by",
                        .run = runOnDrawing(changeMove),
                        .arguments = { { "what", "what to do", true, Kind::TEXT, { "add", "change", "remove" } }, { "name", "the move's, such as walk" }, { "from", "its first frame", false, Kind::WHOLE }, { "to", "its last frame", false, Kind::WHOLE }, { "once", "whether it ends rather than going round", false, Kind::FLAG }, { "direction", "which way it plays", false, Kind::TEXT, directions }, { "rename", "another name for it", false }, IN },
                        .canRun = hasDrawing });
        const auto choose = [](Artwork&, const core::Data&) -> Done { return true; };
        mCommands.add({ .name = "drawing choose", .help = "Goes to a layer and a frame, for what's done next", .run = runOnDrawing(choose), .arguments = { FRAME, LAYER, IN }, .canRun = hasDrawing });
        CORE_ASSERT(mCommands.find("drawing layer") != nullptr);
        CORE_ASSERT(mCommands.find("drawing move") != nullptr);
    }

    void Editor::addPaintCommands()
    {
        const auto hasDrawing = [this]() { return mDrawings.getShown() != nullptr; };
        const auto undo = [](Artwork& artwork, const core::Data&) -> Done { return artwork.undo() ? Done(true) : Done::failure("there's nothing to undo in it"); };
        const auto redo = [](Artwork& artwork, const core::Data&) -> Done { return artwork.redo() ? Done(true) : Done::failure("there's nothing to do again in it"); };
        const Argument anywhere = { "anywhere", "whether pixels that aren't joined to it count too", false, Kind::FLAG };
        mCommands.add({ .name = "drawing paint",
                        .help = "Paints on a layer: dots, a line through places, a box or an oval between two corners, or fills what's alike",
                        .run = runOnDrawing(paint),
                        .arguments = { { "what", "what to paint", true, Kind::TEXT, { "dots", "line", "box", "oval", "fill" } }, { "at", "places from the top left, such as \"3,4 9,4\"" }, { "color", "such as #ff8800, or none to rub out" }, { "size", "how many pixels across the brush is", false, Kind::WHOLE }, { "round", "whether a large brush is round", false, Kind::FLAG }, { "filled", "whether a box or an oval is", false, Kind::FLAG }, { "mirror", "whether the other half has it too", false, Kind::TEXT, { "across", "down", "both" } }, anywhere, LAYER, FRAME, IN },
                        .canRun = hasDrawing });
        mCommands.add({ .name = "drawing write",
                        .help = "Paints rows of letters, as \"drawing show\" gives them. A dot leaves what's there.",
                        .run = runOnDrawing(writeRows),
                        .arguments = { { "rows", "with / between them, such as .aa./abba" }, { "colors", "what each letter is, such as a=#ff8800,b=#202020" }, { "at", "where its top left goes, or 0,0 unless given", false }, LAYER, FRAME, IN },
                        .canRun = hasDrawing });
        mCommands.add({ .name = "drawing select", .help = "Has what's done next only be about some pixels", .run = runOnDrawing(selectBy), .arguments = { { "what", "which ones", true, Kind::TEXT, { "all", "none", "others", "box", "alike" } }, { "at", "a box's corners, or the pixel that others are like", false }, anywhere, LAYER, FRAME, IN }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing nudge", .help = "Moves what's selected, or else all that the layer has in the frame", .run = runOnDrawing(nudge), .arguments = { { "by", "how many pixels right and down, such as 2,-1" }, LAYER, FRAME, IN }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing turn", .help = "Flips or turns what's selected, or else all that the layer has in the frame", .run = runOnDrawing(turn), .arguments = { { "how", "across swaps left and right; right and left are a quarter turn", true, Kind::TEXT, { "across", "down", "right", "left" } }, { "all", "whether to turn the whole drawing", false, Kind::FLAG }, LAYER, FRAME, IN }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing size", .help = "Gives the drawing more or less room, or stretches it", .run = runOnDrawing(changeSize), .arguments = { { "size", "in pixels, such as 48x48" }, { "keep", "where what's there stays: middle, top, left, bottom-right and so on", false }, { "stretch", "whether to make what's there that large instead", false, Kind::FLAG }, IN }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing recolor", .help = "Changes a colour for another, in every layer and frame", .run = runOnDrawing(recolor), .arguments = { { "from", "such as #ff8800" }, { "to", "the one instead, or none" }, IN }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing palette", .help = "Gives the drawing's palette, or changes it", .run = [this](const core::Data& given) { return changePalette(given); }, .arguments = { { "colors", "the new ones, such as #ff8800,#202020", false }, IN }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing undo", .help = "Takes the last change to the drawing back", .run = runOnDrawing(undo), .arguments = { IN }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing redo", .help = "Does it again", .run = runOnDrawing(redo), .arguments = { IN }, .canRun = hasDrawing });
        CORE_ASSERT(mCommands.find("drawing paint") != nullptr);
        CORE_ASSERT(mCommands.find("drawing redo") != nullptr);
    }
}
