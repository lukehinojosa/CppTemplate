#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "ImportWindow.h"
#include "editor/Editor.h"
#include "editor/FileGuess.h"

// Commands for bringing in what artists and others make, and for what's chosen about it
namespace editor
{
    using engine::FileChoices;

    namespace
    {
        using Outcome = core::Result<core::Data>;

        const Argument PATH = { "path", "counted from the project's folder, such as assets/hero.aseprite" };

        std::string listNames(std::span<const FileLabel> labels)
        {
            std::string text;
            for (const FileLabel& label : labels)
            {
                text.append(text.empty() ? "" : ", ").append(label.name);
            }
            CORE_ASSERT(!text.empty());
            return text;
        }

        // Such as "character, player"
        core::Result<std::vector<std::string>> readKinds(const std::string& text, std::span<const FileLabel> known)
        {
            using Read = core::Result<std::vector<std::string>>;
            std::vector<std::string> kinds;
            std::size_t at = 0;
            // Bounded: each pass reads up to one more comma
            while (at < text.size())
            {
                const std::size_t end = std::min(text.find(',', at), text.size());
                const std::size_t first = std::min(text.find_first_not_of(' ', at), end);
                const std::string one = text.substr(first, end - first);
                const FileLabel* pKind = findLabel(known, one);
                if (pKind == nullptr)
                {
                    return Read::failure("there's nothing called \"" + one + "\" that a file can be. It can be " + listNames(known));
                }
                kinds.emplace_back(pKind->name);
                at = end + 1;
            }
            CORE_ASSERT(kinds.empty() == text.empty());
            return kinds;
        }

        core::Result<std::string> readLabel(std::span<const FileLabel> labels, const std::string& text)
        {
            const FileLabel* pLabel = findLabel(labels, text);
            CORE_ASSERT(!labels.empty());
            return pLabel != nullptr ? core::Result<std::string>(std::string(pLabel->name)) : core::Result<std::string>::failure("there's no \"" + text + "\" to choose; there's " + listNames(labels));
        }

        // Such as "16x20", or "none" for all in one
        [[nodiscard]] bool readFrames(const std::string& text, FileChoices& choices)
        {
            int width = 0;
            int height = 0;
            CORE_ASSERT(!text.empty());
            // NOLINTNEXTLINE(bugprone-unchecked-string-to-number-conversion): how many it found says whether they're there
            const bool isSize = std::sscanf(text.c_str(), "%dx%d", &width, &height) == 2 && width > 0 && height > 0;
            choices.frameWidth = isSize ? width : 0;
            choices.frameHeight = isSize ? height : 0;
            CORE_ASSERT(choices.isCut() == isSize);
            return isSize || text == "none";
        }

        core::Result<bool> changeSize(const core::Data& given, const FileFacts* pFacts, FileChoices& choices)
        {
            using Changed = core::Result<bool>;
            const float height = (float)given.get("height").getNumber();
            const float pixels = (float)given.get("pixels").getNumber((double)choices.pixelsPerMetre);
            if ((given.has("height") && height <= 0.0f) || (given.has("pixels") && pixels <= 0.0f))
            {
                return Changed::failure("its size has to be more than nothing");
            }
            choices.pixelsPerMetre = pixels;
            if (!given.has("height"))
            {
                return true;
            }
            const float tall = pFacts != nullptr ? pFacts->findTall(choices) : 0.0f;
            if (tall <= 0.0f)
            {
                return Changed::failure("how tall it is isn't known yet, so there's nothing to go by");
            }
            if (pFacts->sort == FileFacts::Sort::MODEL)
            {
                choices.scale = height / pFacts->size.y;
            }
            else
            {
                choices.pixelsPerMetre = (float)pFacts->findShownHeight(choices) / height;
            }
            CORE_ASSERT(choices.scale > 0.0f);
            CORE_ASSERT(choices.pixelsPerMetre >= 0.0f);
            return true;
        }

        // Changes those that it's given
        core::Result<bool> change(const core::Data& given, const std::string& path, const FileFacts* pFacts, std::span<const FileLabel> kindsKnown, FileChoices& choices)
        {
            using Changed = core::Result<bool>;
            if (given.has("as"))
            {
                const core::Result<std::vector<std::string>> kinds = readKinds(given.get("as").getText(), kindsKnown);
                if (!kinds.isOk())
                {
                    return Changed::failure(kinds.getError());
                }
                choices.kinds = kinds.getValue();
                choices.body = pFacts != nullptr ? guessBody(*pFacts, choices.kinds, path) : choices.body;
            }
            for (const bool isView : { true, false })
            {
                const std::string name = isView ? "view" : "body";
                const core::Result<std::string> chosen = given.has(name) ? readLabel(isView ? getFileViews() : getFileBodies(), given.get(name).getText()) : core::Result<std::string>(std::string());
                if (!chosen.isOk())
                {
                    return Changed::failure(chosen.getError());
                }
                std::string& kept = isView ? choices.view : choices.body;
                kept = given.has(name) ? chosen.getValue() : kept;
            }
            if (given.has("smooth"))
            {
                choices.isSmooth = given.get("smooth").getFlag();
            }
            if (given.has("frames") && !readFrames(given.get("frames").getText(), choices))
            {
                return Changed::failure("frames have to be like 16x20, or none");
            }
            choices.isByRow = given.get("rows").getFlag(choices.isByRow);
            choices.framesPerSecond = std::clamp((float)given.get("speed").getNumber((double)choices.framesPerSecond), 0.1f, 240.0f);
            choices.loudness = std::clamp((float)given.get("loudness").getNumber((double)choices.loudness), 0.0f, 100.0f);
            return changeSize(given, pFacts, choices);
        }
    }

    core::Data Editor::describeImport(const std::string& path)
    {
        const FileChoices choices = mImporter.getChoices(path);
        const FileFacts* pFacts = mImporter.findFacts(path);
        const Originals::Original* pOriginal = mImporter.getOriginals().find(path);
        core::Data data = core::Data::makeGroup();
        CORE_ASSERT(!path.empty());
        data.set("path", path);
        core::Data kinds = core::Data::makeList();
        std::for_each(choices.kinds.begin(), choices.kinds.end(), [&kinds](const std::string& kind) { kinds.add(kind); });
        data.set("as", std::move(kinds));
        data.set("view", choices.view);
        if (pFacts != nullptr)
        {
            data.set("about", pFacts->describe());
            core::Data moves = core::Data::makeList();
            const std::vector<FileFacts::Move> chosen = pFacts->listMoves(choices);
            std::for_each(chosen.begin(), chosen.end(), [&moves](const FileFacts::Move& move) { moves.add(move.name); });
            data.set("moves", std::move(moves));
        }
        const bool isInMenu = std::find(choices.kinds.begin(), choices.kinds.end(), "ui") != choices.kinds.end();
        if (pFacts != nullptr && (pFacts->sort == FileFacts::Sort::MODEL || (pFacts->sort == FileFacts::Sort::PICTURE && !isInMenu)))
        {
            data.set("height", std::round((double)pFacts->findTall(choices) * 1000.0) / 1000.0);
            data.set("body", choices.body);
        }
        if (choices.isSmooth.has_value())
        {
            data.set("smooth", *choices.isSmooth);
        }
        if (choices.isCut())
        {
            data.set("frames", std::to_string(choices.frameWidth) + "x" + std::to_string(choices.frameHeight));
        }
        data.set("follows", pOriginal != nullptr ? pOriginal->from : std::string());
        if (!mImporter.findProblem(path).empty())
        {
            data.set("problem", mImporter.findProblem(path));
        }
        CORE_ASSERT(data.has("follows"));
        return data;
    }

    core::Result<core::Data> Editor::importAsset(const core::Data& given)
    {
        const core::Result<std::vector<std::string>> kinds = readKinds(given.get("as").getText());
        const core::Result<std::string> view = given.has("view") ? readLabel(getFileViews(), given.get("view").getText()) : core::Result<std::string>(std::string());
        if (!kinds.isOk() || !view.isOk())
        {
            return Outcome::failure(kinds.isOk() ? view.getError() : kinds.getError());
        }
        const Importer::Wish wish = { kinds.getValue(), view.getValue(), given.get("replace").getFlag(), given.get("alone").getFlag() };
        const core::Result<std::string> made = mImporter.bringIn(given.get("file").getText(), ProjectFiles::tidy(given.get("folder").getText(ProjectFiles::ASSETS)), wish);
        CORE_ASSERT(made.isOk() || !made.getError().empty());
        return made.isOk() ? Outcome(core::Data(made.getValue())) : Outcome::failure(made.getError());
    }

    std::optional<core::Result<core::Data>> Editor::finishImport(const core::Data& started)
    {
        const std::string path = started.isGroup() ? started.get("path").getText() : started.getText();
        const ProjectFiles::Entry* pEntry = mFiles.find(path);
        CORE_ASSERT(!path.empty());
        if (pEntry == nullptr || pEntry->isFolder || FileFacts::findSort(path) == FileFacts::Sort::OTHER)
        {
            return Outcome(core::Data(path));
        }
        if (!mImporter.isKnown(path))
        {
            return std::nullopt;
        }
        return Outcome(describeImport(path));
    }

    core::Result<core::Data> Editor::chooseAbout(const core::Data& given)
    {
        const std::string path = ProjectFiles::tidy(given.get("path").getText());
        const ProjectFiles::Entry* pEntry = mFiles.find(path);
        if (pEntry == nullptr || pEntry->isFolder || FileFacts::findSort(path) == FileFacts::Sort::OTHER)
        {
            return Outcome::failure(pEntry == nullptr ? "there's no file at " + given.get("path").getText() + "; \"asset list\" lists them" : "there's nothing to choose about " + path);
        }
        const bool isGuess = given.get("again").getFlag();
        FileChoices choices = mImporter.hasChoices(path) && !isGuess ? mImporter.getChoices(path) : mImporter.guess(path);
        const core::Result<bool> changed = change(given, path, mImporter.findFacts(path), listKinds(), choices);
        if (!changed.isOk())
        {
            return Outcome::failure(changed.getError());
        }
        const core::Result<bool> chosen = given.getCount() > 1 ? mImporter.choose(path, choices) : core::Result<bool>(true); // With only the path it just tells
        CORE_ASSERT(chosen.isOk() || !chosen.getError().empty());
        return chosen.isOk() ? Outcome(describeImport(path)) : Outcome::failure(chosen.getError());
    }

    void Editor::reviewImports(const std::vector<std::string>& paths)
    {
        ImportWindow& window = static_cast<ImportWindow&>(*find("Import"));
        std::vector<std::string> shown;
        for (const std::string& path : paths)
        {
            for (const ProjectFiles::Entry& entry : mFiles.getAll())
            {
                const bool isInside = entry.path == path || entry.path.starts_with(path + "/");
                if (isInside && !entry.isFolder && FileFacts::findSort(entry.path) != FileFacts::Sort::OTHER)
                {
                    shown.push_back(entry.path);
                }
            }
        }
        if (shown.empty())
        {
            return;
        }
        CORE_ASSERT(shown.size() <= mFiles.getAll().size() * paths.size());
        window.review(std::move(shown));
        showBeside("Import", "Scene");
        CORE_ASSERT(window.isOpen());
    }

    std::vector<FileLabel> Editor::listKinds() const
    {
        std::vector<FileLabel> kinds;
        for (const Category& category : mLibrary.getCategories())
        {
            kinds.push_back({ category.name, category.label.c_str(), category.help.c_str() });
        }
        CORE_ASSERT(!kinds.empty());
        return kinds;
    }

    core::Result<std::vector<std::string>> Editor::readKinds(const std::string& text) const
    {
        CORE_ASSERT(!mLibrary.getCategories().empty());
        return editor::readKinds(text, listKinds());
    }

    Outcome Editor::browseFiles()
    {
        std::string endings = std::string(engine::PICTURE_ENDINGS) + " " + std::string(engine::MODEL_ENDINGS) + " " + std::string(engine::SOUND_ENDINGS);
        std::erase(endings, '.');
        std::replace(endings.begin(), endings.end(), ' ', ';');
        CORE_ASSERT(mpProject != nullptr);
        CORE_ASSERT(endings.find(";;") == std::string::npos);
        mHost.chooseFiles("Pictures, models and sounds", endings);
        return core::Data();
    }

    void Editor::addImportCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const std::string kinds = "what it is: " + listNames(getFileKinds()) + "; several with commas between them";
        const std::string views = "where it's seen from: " + listNames(getFileViews());
        const auto review = [this](const core::Data& given) -> Outcome
        {
            const std::string path = ProjectFiles::tidy(given.get("path").getText());
            const bool isThere = mFiles.find(path) != nullptr;
            if (isThere)
            {
                reviewImports({ path });
            }
            return isThere ? Outcome(core::Data(path)) : Outcome::failure("there's no file at " + given.get("path").getText());
        };
        mCommands.add({ .name = "asset import",
                        .help = "Brings a file or folder from anywhere into the project. It guesses what it is, and follows the original when that's saved.",
                        .run = [this](const core::Data& given) { return importAsset(given); },
                        .arguments = { { "file", "the one to bring in", true, Argument::Kind::PATH },
                                       { "folder", "where in the project, or assets unless given", false },
                                       { "as", kinds, false },
                                       { "view", views, false },
                                       { "replace", "whether to write over one that's there", false, Argument::Kind::FLAG },
                                       { "alone", "whether to leave it be when the original is saved", false, Argument::Kind::FLAG } },
                        .finish = [this](const core::Data& started) { return finishImport(started); },
                        .canRun = hasProject });
        mCommands.add({ .name = "asset browse", .help = "Asks which files to bring in, with the computer's own window for that", .run = [this](const core::Data&) { return browseFiles(); }, .menu = "File/Bring In Files...", .canRun = hasProject });
        mCommands.add({ .name = "asset choose",
                        .help = "Tells what was chosen about a picture, a model or a sound, or changes that",
                        .run = [this](const core::Data& given) { return chooseAbout(given); },
                        .arguments = { PATH,
                                       { "as", kinds, false },
                                       { "view", views, false },
                                       { "smooth", "a picture: no keeps its pixels crisp", false, Argument::Kind::FLAG },
                                       { "frames", "a picture: how large each one in it is, such as 16x20, or none", false },
                                       { "speed", "a picture: how many frames a second", false, Argument::Kind::NUMBER },
                                       { "rows", "a picture that's cut: whether each row of it is a move", false, Argument::Kind::FLAG },
                                       { "pixels", "a picture: how many of them make a metre", false, Argument::Kind::NUMBER },
                                       { "height", "a picture or a model: how tall it stands, in metres", false, Argument::Kind::NUMBER },
                                       { "body", "a picture or a model: what it has to bump into, which is " + listNames(getFileBodies()), false },
                                       { "loudness", "a sound: how many times as loud as in the file", false, Argument::Kind::NUMBER },
                                       { "again", "whether to start over from what the editor would guess", false, Argument::Kind::FLAG } },
                        .canRun = hasProject });
        mCommands.add({ .name = "asset review", .help = "Shows a file or folder in the Import window, with all that can be chosen about it", .run = review, .arguments = { PATH }, .canRun = hasProject });
        addFollowCommands();
        addModelCommands();
        CORE_ASSERT(mCommands.find("asset import") != nullptr);
        CORE_ASSERT(mCommands.find("asset choose") != nullptr);
    }

    void Editor::addFollowCommands()
    {
        const auto hasProject = [this]() { return mpProject != nullptr; };
        const auto follow = [this](const core::Data& given) -> Outcome
        {
            const std::string path = ProjectFiles::tidy(given.get("path").getText());
            const core::Result<bool> followed = mImporter.follow(path, given.get("file").getText());
            return followed.isOk() ? Outcome(describeImport(path)) : Outcome::failure(followed.getError());
        };
        const auto stop = [this](const core::Data& given) -> Outcome
        {
            const std::string path = ProjectFiles::tidy(given.get("path").getText());
            return !path.empty() && mImporter.getOriginals().stop(path) ? Outcome(core::Data(path)) : Outcome::failure(given.get("path").getText() + " doesn't follow anything");
        };
        const auto prepare = [this](const core::Data& given) -> Outcome
        {
            const std::string path = ProjectFiles::tidy(given.get("path").getText());
            if (mFiles.find(path) == nullptr || !FileChoices::needsPreparing(path))
            {
                return Outcome::failure(mFiles.find(path) == nullptr ? "there's no file at " + given.get("path").getText() : "only .blend and .fbx files are prepared; games read " + path + " as it is");
            }
            mImporter.prepare(path);
            return core::Data(path);
        };
        mCommands.add({ .name = "asset follow", .help = "Has a file change whenever its original outside of the project is saved", .run = follow, .arguments = { PATH, { "file", "the original", true, Argument::Kind::PATH } }, .canRun = hasProject });
        mCommands.add({ .name = "asset unfollow", .help = "Leaves a file as it is, whatever is done to its original", .run = stop, .arguments = { PATH }, .canRun = hasProject });
        mCommands.add({ .name = "asset prepare",
                        .help = "Has Blender make what games read out of a .blend or .fbx file again, which also happens whenever one is saved",
                        .run = prepare,
                        .arguments = { PATH },
                        .finish = [this](const core::Data& started) -> std::optional<Outcome>
                        {
                            const std::string problem = mImporter.findProblem(started.getText());
                            return mImporter.isPreparing(started.getText()) ? std::nullopt : std::optional<Outcome>(problem.empty() ? Outcome(started) : Outcome::failure(problem));
                        },
                        .canRun = hasProject });
        CORE_ASSERT(mCommands.find("asset follow") != nullptr);
        CORE_ASSERT(mCommands.find("asset prepare") != nullptr);
    }
}
