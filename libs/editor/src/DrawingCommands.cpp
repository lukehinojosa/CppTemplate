#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <iterator>
#include <map>
#include <optional>
#include <utility>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "PixelWindow.h"
#include "editor/Editor.h"
#include "editor/FileGuess.h"

// Commands for the drawings that are open in the Pixel Editor: their files, layers, frames and moves
namespace editor
{
    using Outcome = core::Result<core::Data>;
    using Picture = Artwork::Picture;

    namespace
    {
        const Argument IN = { "in", "the drawing's file, or the one in front unless given", false };
        constexpr const char* NEW_FOLDER = "assets/drawings/";

        // Two whole numbers, such as "16,24" or "16x24"
        std::optional<Dot> readPair(const std::string& text)
        {
            char* pEnd = nullptr;
            const long x = std::strtol(text.c_str(), &pEnd, 10);
            if (pEnd == text.c_str() || (*pEnd != ',' && *pEnd != 'x'))
            {
                return std::nullopt;
            }
            const char* pSecond = pEnd + 1;
            const long y = std::strtol(pSecond, &pEnd, 10);
            CORE_ASSERT(pEnd != nullptr);
            return pEnd != pSecond && *pEnd == '\0' ? std::optional(Dot{ (int)x, (int)y }) : std::nullopt;
        }

        core::Data describeMove(const Picture::Tag& tag)
        {
            core::Data shown = core::Data::makeGroup();
            CORE_ASSERT(tag.from <= tag.to);
            shown.set("name", tag.name);
            shown.set("from", (std::int64_t)tag.from + 1);
            shown.set("to", (std::int64_t)tag.to + 1);
            shown.set("once", tag.repeats == 1);
            shown.set("direction", std::string(PixelWindow::DIRECTIONS[(std::size_t)tag.direction].name));
            return shown;
        }

        core::Data describeLayer(const Picture::Layer& layer)
        {
            core::Data shown = core::Data::makeGroup();
            shown.set("name", layer.name);
            shown.set("kind", layer.sort == Picture::Layer::Sort::GROUP ? "group" : layer.sort == Picture::Layer::Sort::TILES ? "tiles" : "picture");
            shown.set("depth", (std::int64_t)layer.depth);
            shown.set("shown", layer.has(Picture::Layer::SHOWN));
            shown.set("locked", !layer.has(Picture::Layer::CHANGEABLE));
            shown.set("strength", (std::int64_t)layer.strength);
            CORE_ASSERT(shown.isGroup());
            return shown;
        }

        // How a frame looks, as rows of letters with what each stands for
        core::Result<core::Data> describePixels(const engine::Image& picture)
        {
            constexpr std::string_view LETTERS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
            constexpr int MOST = 160;
            std::map<std::string, char> letters;
            core::Data colors = core::Data::makeGroup();
            core::Data rows = core::Data::makeList();
            if (picture.getWidth() > MOST || picture.getHeight() > MOST)
            {
                return Outcome::failure("it's too large to be written as letters; --part has only some of it, and \"drawing export\" makes a picture");
            }
            for (int y = 0; y < picture.getHeight(); y++)
            {
                std::string row;
                for (int x = 0; x < picture.getWidth(); x++)
                {
                    const engine::Color color = picture.getPixel(x, y);
                    const std::string written = engine::writeColor(color);
                    if (color.a > 0 && !letters.contains(written))
                    {
                        if (letters.size() >= LETTERS.size())
                        {
                            return Outcome::failure("it has too many colours to be written as letters; \"drawing export\" makes a picture");
                        }
                        letters[written] = LETTERS[letters.size()];
                        colors.set(std::string(1, letters[written]), written);
                    }
                    row += color.a > 0 ? letters[written] : '.';
                }
                rows.add(row);
            }
            core::Data shown = core::Data::makeGroup();
            shown.set("rows", std::move(rows));
            shown.set("colors", std::move(colors));
            CORE_ASSERT(shown.get("rows").getCount() == (std::size_t)picture.getHeight());
            return shown;
        }
    }

    core::Result<Drawings::Drawing*> Editor::findDrawing(const core::Data& given)
    {
        using Found = core::Result<Drawings::Drawing*>;
        const std::string path = ProjectFiles::tidy(given.get("in").getText());
        if (!path.empty())
        {
            return mDrawings.open(path);
        }
        CORE_ASSERT(mpProject != nullptr);
        return mDrawings.getShown() != nullptr ? Found(mDrawings.getShown()) : Found::failure("no drawing is open; \"drawing open\" opens one, and \"drawing new\" makes one");
    }

    Outcome Editor::changeDrawing(const core::Data& given, const std::function<Artwork::Done(Artwork&)>& act)
    {
        const core::Result<Drawings::Drawing*> found = findDrawing(given);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        const Artwork::Done done = act(found.getValue()->artwork);
        CORE_ASSERT(done.isOk() || !done.getError().empty());
        return done.isOk() ? Outcome(describeDrawing(*found.getValue())) : Outcome::failure(done.getError());
    }

    core::Data Editor::describeDrawing(const Drawings::Drawing& drawing) const
    {
        const Picture& picture = drawing.artwork.getPicture();
        core::Data shown = core::Data::makeGroup();
        shown.set("path", drawing.path);
        shown.set("saved", drawing.artwork.isSaved());
        shown.set("front", mDrawings.getShown() == &drawing);
        shown.set("width", (std::int64_t)picture.width);
        shown.set("height", (std::int64_t)picture.height);
        shown.set("layer", drawing.artwork.getChosenLayer().name);
        shown.set("frame", (std::int64_t)drawing.artwork.getFrame() + 1);
        shown.set("frames", (std::int64_t)picture.frames.size());
        core::Data layers = core::Data::makeList();
        std::for_each(picture.layers.rbegin(), picture.layers.rend(), [&layers](const Picture::Layer& layer) { layers.add(describeLayer(layer)); });
        shown.set("layers", std::move(layers));
        core::Data moves = core::Data::makeList();
        std::for_each(picture.tags.begin(), picture.tags.end(), [&moves](const Picture::Tag& tag) { moves.add(describeMove(tag)); });
        shown.set("moves", std::move(moves));
        CORE_ASSERT(!picture.layers.empty());
        return shown;
    }

    Outcome Editor::openDrawing(const std::string& path)
    {
        const core::Result<Drawings::Drawing*> opened = mDrawings.open(path);
        if (!opened.isOk())
        {
            return Outcome::failure(opened.getError());
        }
        Window* pWindow = find(PixelWindow::TITLE);
        CORE_ASSERT(pWindow != nullptr);
        pWindow != nullptr ? show(*pWindow) : void();
        return describeDrawing(*opened.getValue());
    }

    void Editor::startDrawing(const std::string& name, const std::string& thing)
    {
        PixelWindow* pWindow = static_cast<PixelWindow*>(find(PixelWindow::TITLE));
        CORE_ASSERT(mpProject != nullptr);
        if (CORE_ASSERT(pWindow != nullptr))
        {
            pWindow->startNew(name, thing);
            show(*pWindow);
        }
    }

    Outcome Editor::makeDrawing(const core::Data& given)
    {
        const std::string name = given.get("name").getText();
        const std::string ending = Drawings::isLayered(name) ? "" : ".aseprite";
        const std::string path = ProjectFiles::tidy((name.starts_with("assets/") ? "" : NEW_FOLDER) + name + ending);
        const std::optional<Dot> size = readPair(given.get("size").getText("32x32"));
        const std::string kinds = given.get("as").getText();
        const core::Result<std::vector<std::string>> read = kinds.empty() ? core::Result<std::vector<std::string>>(std::vector<std::string>()) : readKinds(kinds);
        if (!size.has_value() || !read.isOk() || name.empty())
        {
            return Outcome::failure(name.empty() ? "it needs a name, such as hero" : !size.has_value() ? "a size is two numbers, such as 32x32" : read.getError());
        }
        const std::string thing = given.get("for").getText();
        const core::Result<const Thing*> looked = thing.empty() ? core::Result<const Thing*>(nullptr) : mLibrary.findNamed(thing);
        if (!looked.isOk())
        {
            return Outcome::failure(looked.getError());
        }
        const std::string view = given.get("view").getText();
        const core::Result<Drawings::Drawing*> made = mDrawings.make(path, size->x, size->y, { .kinds = read.getValue(), .view = view, .isSmooth = false });
        if (!made.isOk())
        {
            return Outcome::failure(made.getError());
        }
        if (!thing.empty())
        {
            core::Data next = core::Data::makeGroup();
            next.set("name", thing);
            next.set("part", "looks");
            next.set("what", path);
            use("thing add", next);
        }
        CORE_ASSERT(mFiles.find(path) != nullptr);
        return openDrawing(path);
    }

    Outcome Editor::saveDrawings(const core::Data& given)
    {
        const std::string to = ProjectFiles::tidy(given.get("as").getText());
        std::vector<Drawings::Drawing*> wanted;
        if (given.get("all").getFlag())
        {
            const std::vector<std::string> unsaved = mDrawings.listUnsaved();
            std::transform(unsaved.begin(), unsaved.end(), std::back_inserter(wanted), [this](const std::string& path) { return mDrawings.find(path); });
        }
        else
        {
            const core::Result<Drawings::Drawing*> found = findDrawing(given);
            if (!found.isOk())
            {
                return Outcome::failure(found.getError());
            }
            wanted.push_back(found.getValue());
        }
        core::Data paths = core::Data::makeList();
        for (Drawings::Drawing* pDrawing : wanted)
        {
            const core::Result<bool> saved = to.empty() || wanted.size() > 1 ? mDrawings.save(*pDrawing) : mDrawings.saveAs(*pDrawing, to);
            if (!saved.isOk())
            {
                return Outcome::failure(saved.getError());
            }
            paths.add(pDrawing->path);
        }
        CORE_ASSERT(paths.getCount() == wanted.size());
        return paths;
    }

    Outcome Editor::convertDrawing(const core::Data& given)
    {
        const core::Result<Drawings::Drawing*> found = findDrawing(given);
        if (!found.isOk() || Drawings::isLayered(found.getValue()->path))
        {
            return Outcome::failure(found.isOk() ? found.getValue()->path + " has room for layers and frames already" : found.getError());
        }
        const std::string from = found.getValue()->path;
        const std::string to = std::filesystem::path(from).replace_extension(".aseprite").generic_string();
        Outcome moved = moveAsset(from, to); // With everything that uses it
        if (!moved.isOk())
        {
            return moved;
        }
        const core::Result<bool> saved = mDrawings.save(*found.getValue());
        CORE_ASSERT(found.getValue()->path == to);
        return saved.isOk() ? moved : Outcome::failure(saved.getError());
    }

    Outcome Editor::showDrawing(const core::Data& given)
    {
        const core::Result<Drawings::Drawing*> found = findDrawing(given);
        if (!found.isOk())
        {
            return Outcome::failure(found.getError());
        }
        const Artwork& artwork = found.getValue()->artwork;
        const std::int64_t frame = given.get("frame").getWhole(artwork.getFrame() + 1);
        if (frame < 1 || frame > (std::int64_t)artwork.getPicture().frames.size())
        {
            return Outcome::failure("it has frames 1 to " + std::to_string(artwork.getPicture().frames.size()));
        }
        const engine::Image whole = artwork.getPicture().mix((std::size_t)frame - 1);
        const std::string part = given.get("part").getText();
        const std::size_t middle = part.find(' ');
        const std::optional<Dot> corner = readPair(part.substr(0, middle));
        const std::optional<Dot> size = middle != std::string::npos ? readPair(part.substr(middle + 1)) : std::nullopt;
        if (!part.empty() && (!corner.has_value() || !size.has_value() || size->x < 1 || size->y < 1))
        {
            return Outcome::failure("a part is where it begins and how large it is, such as \"8,0 16x16\"");
        }
        const bool isPart = corner.has_value() && size.has_value();
        Outcome pixels = describePixels(isPart ? whole.getPart(corner->x, corner->y, size->x, size->y) : whole);
        if (!pixels.isOk())
        {
            return pixels;
        }
        core::Data shown = describeDrawing(*found.getValue());
        shown.set("rows", pixels.getValue().get("rows"));
        shown.set("colors", pixels.getValue().get("colors"));
        CORE_ASSERT(shown.isGroup());
        return shown;
    }

    Outcome Editor::exportDrawing(const core::Data& given)
    {
        constexpr std::int64_t MOST_TIMES = 32;
        const core::Result<Drawings::Drawing*> found = findDrawing(given);
        const std::int64_t times = given.get("scale").getWhole(1);
        if (!found.isOk() || times < 1 || times > MOST_TIMES)
        {
            return Outcome::failure(found.isOk() ? "the scale is from 1 to 32" : found.getError());
        }
        const Artwork& artwork = found.getValue()->artwork;
        const Picture& picture = artwork.getPicture();
        const std::int64_t count = (std::int64_t)picture.frames.size();
        const bool isAll = given.get("all").getFlag();
        const std::int64_t first = isAll ? 1 : given.get("frame").getWhole(artwork.getFrame() + 1);
        if (first < 1 || first > count)
        {
            return Outcome::failure("it has frames 1 to " + std::to_string(count));
        }
        const std::int64_t last = isAll ? count : first;
        engine::Image sheet((int)(picture.width * (last - first + 1) * times), (int)(picture.height * times), engine::BLANK);
        for (std::int64_t frame = first; frame <= last; frame++)
        {
            const engine::Image one = picture.mix((std::size_t)frame - 1);
            const int left = (int)((frame - first) * picture.width * times);
            for (int i = 0; i < picture.width * picture.height * (int)(times * times); i++)
            {
                const int x = i % (picture.width * (int)times);
                const int y = i / (picture.width * (int)times);
                sheet.setPixel(left + x, y, one.getPixel(x / (int)times, y / (int)times));
            }
        }
        const std::string path = given.get("path").getText();
        CORE_ASSERT(!sheet.isEmpty());
        return sheet.save(path) ? Outcome(core::Data(path)) : Outcome::failure("couldn't write " + path);
    }

    void Editor::addDrawingCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto hasDrawing = [this]() { return mDrawings.getShown() != nullptr; };
        const auto open = [this](const core::Data& given) -> Outcome { return openDrawing(ProjectFiles::tidy(given.get("path").getText())); };
        const auto list = [this](const core::Data&) -> Outcome
        {
            core::Data all = core::Data::makeList();
            std::for_each(mDrawings.getAll().begin(), mDrawings.getAll().end(), [this, &all](const std::unique_ptr<Drawings::Drawing>& pDrawing) { all.add(describeDrawing(*pDrawing)); });
            return all;
        };
        const auto close = [this](const core::Data& given) -> Outcome
        {
            const core::Result<Drawings::Drawing*> found = findDrawing(given);
            if (!found.isOk() || (!found.getValue()->artwork.isSaved() && !given.get("discard").getFlag()))
            {
                return Outcome::failure(found.isOk() ? found.getValue()->path + " has changes that aren't saved. Save them with \"drawing save\", or give them up with --discard" : found.getError());
            }
            const std::string path = found.getValue()->path;
            mDrawings.close(path);
            return core::Data(path);
        };
        const Argument frame = { "frame", "counted from 1, or the one that's chosen unless given", false, Argument::Kind::WHOLE };
        mCommands.add({ .name = "drawing new",
                        .help = "Makes an empty drawing in the project and opens it in the Pixel Editor",
                        .run = [this](const core::Data& given) { return makeDrawing(given); },
                        .arguments = { { "name", "such as hero, which is put in " + std::string(NEW_FOLDER) + ", or a whole path" }, { "size", "in pixels, or 32x32 unless given", false }, { "as", "what it is, such as character", false }, { "view", "where it's seen from, such as side", false }, { "for", "something in the Library whose looks it's to be", false } },
                        .canRun = hasProject });
        const auto start = [this](const core::Data& given) -> Outcome
        {
            startDrawing(given.get("name").getText(), given.get("for").getText());
            return core::Data();
        };
        mCommands.add({ .name = "drawing start", .help = "Asks what a new drawing is to be, in the Pixel Editor", .run = start, .arguments = { { "name", "to begin with", false }, { "for", "something in the Library whose looks it's to be", false } }, .menu = "File/New Drawing...", .canRun = hasProject });
        mCommands.add({ .name = "drawing open", .help = "Opens an .aseprite or .png file in the Pixel Editor", .run = open, .arguments = { { "path", "the file's, such as assets/hero.aseprite" } }, .canRun = hasProject });
        mCommands.add({ .name = "drawing list", .help = "Lists the drawings that are open, with their layers, frames and moves", .run = list, .canRun = hasProject });
        mCommands.add({ .name = "drawing close", .help = "Closes a drawing", .run = close, .arguments = { IN, { "discard", "whether to give up changes that aren't saved", false, Argument::Kind::FLAG } }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing save", .help = "Saves a drawing, which the game has at once, even while it's played", .run = [this](const core::Data& given) { return saveDrawings(given); }, .arguments = { IN, { "as", "another file to save it as", false }, { "all", "whether to save all that are open", false, Argument::Kind::FLAG } }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing convert", .help = "Makes a .png an .aseprite file with room for layers and frames, and has everything that used the one use the other", .run = [this](const core::Data& given) { return convertDrawing(given); }, .arguments = { IN }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing show", .help = "Shows a frame as rows of letters, with the colour that each stands for", .run = [this](const core::Data& given) { return showDrawing(given); }, .arguments = { frame, { "part", "only some of it, such as \"8,0 16x16\"", false }, IN }, .canRun = hasDrawing });
        mCommands.add({ .name = "drawing export",
                        .help = "Writes a frame as a picture, or all of them side by side",
                        .run = [this](const core::Data& given) { return exportDrawing(given); },
                        .arguments = { { "path", "where to, such as hero.png", true, Argument::Kind::PATH }, frame, { "all", "whether to have every frame", false, Argument::Kind::FLAG }, { "scale", "how many times as large", false, Argument::Kind::WHOLE }, IN },
                        .canRun = hasDrawing });
        addLayerCommands();
        addPaintCommands();
        CORE_ASSERT(mCommands.find("drawing new") != nullptr);
        CORE_ASSERT(mCommands.find("drawing paint") != nullptr);
    }
}
