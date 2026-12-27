#include <algorithm>
#include <filesystem>

#include <core/Assert.h>
#include <engine/HostWindow.h>
#include <engine/Tools.h>

#include "PackagesWindow.h"
#include "ProjectWindow.h"
#include "editor/Editor.h"
#include "editor/Library.h"
#include "editor/PackageMaker.h"

// Commands for making packages out of what's in the open project
namespace editor
{
    namespace fs = std::filesystem;

    namespace
    {
        using Outcome = core::Result<core::Data>;

        core::Data writeParts(const std::vector<PackageMaker::Part>& parts)
        {
            core::Data all = core::Data::makeGroup();
            for (const PackageMaker::Part& part : parts)
            {
                CORE_ASSERT(!part.path.empty());
                all.set(part.path, part.by.empty() ? "chosen" : "used by " + part.by);
            }
            CORE_ASSERT(all.getCount() == parts.size());
            return all;
        }
    }

    core::Result<std::vector<std::string>> Editor::readChosen(const std::string& text) const
    {
        using Read = core::Result<std::vector<std::string>>;
        std::vector<std::string> chosen;
        std::size_t at = 0;
        // Bounded: by the text's length
        while (at < text.size())
        {
            const std::size_t end = std::min(text.find(',', at), text.size());
            const std::size_t start = std::min(text.find_first_not_of(' ', at), end);
            const std::string name = text.substr(start, text.find_last_not_of(' ', end - (std::size_t)(end > start)) + 1 - start);
            const std::vector<Thing>& things = mLibrary.getThings();
            const auto it = std::find_if(things.begin(), things.end(), [&name](const Thing& thing) { return thing.name == name; }); // As the Library calls it
            const core::Result<std::string> path = name.empty() ? core::Result<std::string>(std::string()) : it != things.end() ? core::Result<std::string>(it->path) : findAsset(name);
            if (!path.isOk())
            {
                return Read::failure(path.getError());
            }
            path.getValue().empty() ? void() : chosen.push_back(path.getValue());
            at = end + 1;
        }
        CORE_ASSERT(chosen.size() <= text.size());
        return chosen.empty() ? Read::failure("nothing was chosen to be in it") : Read(chosen);
    }

    Outcome Editor::gatherPackage(const std::string& text) const
    {
        const core::Result<std::vector<std::string>> chosen = readChosen(text);
        CORE_ASSERT(chosen.isOk() || !chosen.getError().empty());
        if (!chosen.isOk())
        {
            return Outcome::failure(chosen.getError());
        }
        const PackageMaker::Gathered gathered = PackageMaker::gather(mFiles, mPackages.getAdded(), chosen.getValue());
        core::Data answer = core::Data::makeGroup();
        answer.set("files", writeParts(gathered.assets));
        gathered.code.empty() ? void() : answer.set("code", writeParts(gathered.code));
        core::Data needs = core::Data::makeGroup();
        std::for_each(gathered.needs.begin(), gathered.needs.end(), [&needs](const PackageNeed& need) { needs.set(need.id, need.version); });
        needs.getCount() == 0 ? void() : answer.set("needs", std::move(needs));
        core::Data notes = core::Data::makeList();
        std::for_each(gathered.notes.begin(), gathered.notes.end(), [&notes](const std::string& note) { notes.add(note); });
        notes.getCount() == 0 ? void() : answer.set("notes", std::move(notes));
        CORE_ASSERT(answer.has("files"));
        return answer;
    }

    Outcome Editor::makePackage(const core::Data& given)
    {
        const core::Result<std::vector<std::string>> chosen = readChosen(given.get("things").getText());
        PackageInfo info;
        info.name = given.get("name").getText();
        info.id = makePackageId(info.name);
        info.version = given.get("version").getText("1.0");
        info.maker = given.get("maker").getText(mpProject->maker);
        info.about = given.get("about").getText();
        info.license = given.get("license").getText();
        if (!chosen.isOk() || info.id.empty() || !isVersion(info.version))
        {
            return Outcome::failure(!chosen.isOk() ? chosen.getError() : info.id.empty() ? "its name needs some letters from a to z" : info.version + " isn't a version, such as 1.0");
        }
        if (!isAllSaved())
        {
            engine::logWarning("EDITOR: there are changes that aren't saved, so the package won't have them");
        }
        const std::string into = given.get("into").getText(mWorkplace.folder + "/build/made");
        const std::string staged = mFolder + "/packages/making/" + info.id;
        const bool isZip = given.get("as").getText("zip") == "zip";
        const std::string to = into + "/" + info.id;
        std::error_code error;
        fs::remove_all(staged, error);
        fs::create_directories(into, error);
        const core::Result<PackageInfo> there = PackageInfo::readFolder(to);
        if (!isZip && fs::exists(to, error) && (!there.isOk() || there.getValue().id != info.id))
        {
            return Outcome::failure("there's something else in " + to + " already");
        }
        const PackageMaker::Gathered gathered = PackageMaker::gather(mFiles, mPackages.getAdded(), chosen.getValue());
        const std::string picture = static_cast<ProjectWindow&>(*find("Project")).findPictureFile(given.has("picture") ? given.get("picture").getText() : chosen.getValue().front());
        const core::Result<std::string> written = PackageMaker::write(mFiles, gathered, info, staged, picture);
        mMadePackage.packer.stop();
        mMadePackage.problem = written.isOk() ? std::string() : written.getError();
        mMadePackage.place.clear();
        if (!written.isOk())
        {
            return Outcome::failure(written.getError());
        }
        if (isZip)
        {
            mMadePackage.place = into + "/" + info.id + "-" + info.version + ".zip";
            mMadePackage.packer.pack(mWorkplace, staged, mMadePackage.place);
            return core::Data(mMadePackage.place);
        }
        return putMade(staged, to, there.isOk() ? there.getValue().version : std::string());
    }

    Outcome Editor::putMade(const std::string& staged, const std::string& to, const std::string& before)
    {
        std::error_code error;
        CORE_ASSERT(staged != to);
        if (fs::exists(to, error)) // The version before, which somebody may have added to by hand
        {
            const std::string trash = mFolder + "/trash/" + fs::path(to).filename().string() + "-" + before + "-" + std::to_string(mFiles.getVersion());
            fs::remove_all(trash, error);
            fs::create_directories(mFolder + "/trash", error);
            fs::copy(to, trash, fs::copy_options::recursive, error);
            error ? (void)0 : (void)fs::remove_all(to, error);
        }
        if (!error)
        {
            fs::copy(staged, to, fs::copy_options::recursive, error);
        }
        mMadePackage.problem = error ? "couldn't write to " + to : std::string();
        mMadePackage.place = error ? std::string() : to;
        CORE_ASSERT(mMadePackage.place.empty() != mMadePackage.problem.empty());
        mPackages.getShelf().refresh(mPackages.getAdded().getAll());
        return error ? Outcome::failure(mMadePackage.problem) : Outcome(core::Data(to));
    }

    std::optional<Outcome> Editor::finishPacking() const
    {
        if (mMadePackage.packer.isBusy())
        {
            return std::nullopt;
        }
        CORE_ASSERT(mMadePackage.place.empty() || mMadePackage.problem.empty());
        CORE_ASSERT(mWorkplace.folder.empty() || !mWorkplace.folder.ends_with('/'));
        return mMadePackage.place.empty() ? Outcome::failure(mMadePackage.problem.empty() ? "it was stopped" : mMadePackage.problem) : Outcome(core::Data(mMadePackage.place));
    }

    void Editor::addPackageMaking()
    {
        const auto canRun = [this]() { return mpProject != nullptr; };
        std::vector<std::string> licenses;
        std::for_each(getPackageLicenses().begin(), getPackageLicenses().end(), [&licenses](const PackageLicense& license) { licenses.emplace_back(license.pName); });
        const Argument things = { "things", "what it's about, such as crate, post, with commas between them; all they use comes along" };
        const auto showIt = [this](const core::Data&) -> Outcome
        {
            const std::string folder = fs::path(mMadePackage.place).parent_path().make_preferred().string();
            return engine::HostWindow::openOutside(folder) ? Outcome(core::Data(mMadePackage.place)) : Outcome::failure("couldn't open " + folder);
        };
        const auto choose = [this](const core::Data& given) -> Outcome
        {
            const core::Result<std::vector<std::string>> chosen = readChosen(given.get("things").getText());
            if (chosen.isOk())
            {
                PackagesWindow& window = static_cast<PackagesWindow&>(*find("Packages"));
                window.startMaking(chosen.getValue());
                show(window);
            }
            return chosen.isOk() ? Outcome(core::Data("chosen")) : Outcome::failure(chosen.getError());
        };
        const auto entry = [](const core::Data& given) { return PackageMaker::writeEntry(given.get("folder").getText(), given.get("from").getText()); };
        mCommands.add({ .name = "package choose", .help = "Shows the window for making a package, with some things ticked", .run = choose, .arguments = { things }, .canRun = canRun });
        mCommands.add({ .name = "package gather", .help = "What would go in a package of some things", .run = [this](const core::Data& given) { return gatherPackage(given.get("things").getText()); }, .arguments = { things }, .canRun = canRun });
        mCommands.add({ .name = "package make",
                        .help = "Makes a package of some things and all they use, for others to add",
                        .run = [this](const core::Data& given) { return makePackage(given); },
                        .arguments = { { "name", "what it's called" },
                                       things,
                                       { "about", "what it is, in a few words", false },
                                       { "version", "1.0 unless given", false },
                                       { "maker", "who made it, or whoever made the project", false },
                                       { "license", "what others may do with it", false, Argument::Kind::TEXT, licenses },
                                       { "into", "the folder to put it in, such as a source on a shared drive", false, Argument::Kind::PATH },
                                       { "as", "a zip to send, or a folder as sources have", false, Argument::Kind::TEXT, { "zip", "folder" } },
                                       { "picture", "the file that its picture is of, or the first thing", false } },
                        .finish = [this](const core::Data&) { return finishPacking(); },
                        .canRun = [this]() { return mpProject != nullptr && !mMadePackage.packer.isBusy(); } });
        mCommands.add({ .name = "package show", .help = "Opens the folder that the last one made is in", .run = showIt, .canRun = [this]() { return !mMadePackage.place.empty() && !mMadePackage.packer.isBusy(); } });
        mCommands.add({ .name = "package entry",
                        .help = "What to put in a source's list.json for a package",
                        .run = entry,
                        .arguments = { { "folder", "the one with the package in it", true, Argument::Kind::PATH }, { "from", "the web address that others can get it at" } } });
        CORE_ASSERT(mCommands.find("package make") != nullptr);
        CORE_ASSERT(mCommands.find("package gather") != nullptr);
    }
}
