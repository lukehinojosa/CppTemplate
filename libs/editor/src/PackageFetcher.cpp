#include "editor/PackageFetcher.h"

#include <algorithm>
#include <filesystem>
#include <vector>

#include <core/Assert.h>

#include "Files.h"

namespace editor
{
    namespace fs = std::filesystem;

    namespace
    {
        constexpr const char* ANSWER = ".answer.txt"; // Beside the folder

        // Its lines, without what ends them
        std::vector<std::string> splitLines(const std::string& text)
        {
            std::vector<std::string> lines;
            std::size_t at = 0;
            // Bounded: by the text's length
            while (at < text.size())
            {
                const std::size_t end = std::min(text.find('\n', at), text.size());
                lines.push_back(text.substr(at, end - at));
                std::erase(lines.back(), '\r');
                at = end + 1;
            }
            CORE_ASSERT(lines.size() <= text.size());
            return lines;
        }
    }

    void PackageFetcher::start(const Workplace& workplace, const PackageAddress& address, const std::string& folder)
    {
        CORE_ASSERT(!address.place.empty());
        std::error_code error;
        mProblem.clear();
        if (address.kind == PackageAddress::Kind::FOLDER) // Where it is will do
        {
            mIsBusy = true;
            mWork = Work::GET;
            mFolder = address.place;
            mInside = address.inside;
            mProblem = fs::is_directory(address.place, error) ? "" : "there's no folder at " + address.place;
            return;
        }
        run(workplace, Work::GET, address, folder);
        CORE_ASSERT(mIsBusy);
    }

    void PackageFetcher::ask(const Workplace& workplace, const PackageAddress& address, const std::string& folder)
    {
        CORE_ASSERT(address.kind == PackageAddress::Kind::GIT);
        run(workplace, Work::ASK, address, folder);
        CORE_ASSERT(mIsBusy);
    }

    void PackageFetcher::pack(const Workplace& workplace, const std::string& folder, const std::string& zip)
    {
        CORE_ASSERT(!folder.empty());
        CORE_ASSERT(zip.ends_with(".zip"));
        run(workplace, Work::PACK, { .kind = PackageAddress::Kind::ZIP, .place = zip }, folder);
    }

    void PackageFetcher::run(const Workplace& workplace, Work work, const PackageAddress& address, const std::string& folder)
    {
        CORE_ASSERT(!mIsBusy);
        CORE_ASSERT(!folder.empty());
        constexpr const char* KINDS[] = { "folder", "zip", "link", "git" };
        std::error_code error;
        fs::remove(folder + ANSWER, error);
        fs::create_directories(fs::path(folder).parent_path(), error);
        mIsBusy = true;
        mWork = work;
        mFolder = folder;
        mInside = address.inside;
        mProblem.clear();
        mLast.clear();
        const std::string what = work == Work::GET ? "get" : work == Work::ASK ? "ask" : "pack";
        const std::string from = address.kind == PackageAddress::Kind::ZIP ? fs::absolute(address.place, error).generic_string() : address.place;
        const std::string to = fs::absolute(folder, error).generic_string();
        const std::vector<std::string> arguments = { workplace.cmake.empty() ? "cmake" : workplace.cmake, "-DWORK=" + what, std::string("-DKIND=") + KINDS[(std::size_t)address.kind], "-DFROM=" + from, "-DVERSION=" + address.version, "-DTO=" + to, "-DANSWER=" + to + ANSWER, "-P", workplace.folder + "/cmake/FetchPackage.cmake" };
        // Git would otherwise wait for a name and password that nobody can type
        if (!mProgram.start(arguments, { { "GIT_TERMINAL_PROMPT", "0" }, { "GIT_LFS_SKIP_SMUDGE", "1" } }))
        {
            mProblem = "CMake couldn't be started";
        }
    }

    void PackageFetcher::stop()
    {
        mProgram.stop();
        mIsBusy = false;
        mProblem.clear();
        CORE_ASSERT(!mProgram.isRunning());
    }

    std::optional<PackageFetcher::Outcome> PackageFetcher::update()
    {
        if (!mIsBusy)
        {
            return std::nullopt;
        }
        for (const std::string& line : mProgram.readLines())
        {
            mLast = line.empty() ? mLast : line;
        }
        if (mProgram.isRunning())
        {
            return std::nullopt;
        }
        mIsBusy = false;
        if (!mProblem.empty())
        {
            return Outcome::failure(mProblem);
        }
        const std::vector<std::string> said = splitLines(readWhole(mFolder + ANSWER));
        const std::string inside = mInside.empty() ? mFolder : mFolder + "/" + mInside;
        std::error_code error;
        const bool isPlainFolder = said.empty() && mWork == Work::GET && mLast.empty();
        const bool isFine = isPlainFolder || (!said.empty() && said.front() == "fine");
        CORE_ASSERT(!mProgram.isRunning());
        if (!isFine)
        {
            return Outcome::failure(said.size() > 1 ? said[1] : mLast.empty() ? "it couldn't be fetched" : mLast);
        }
        if (mWork == Work::GET && !fs::is_directory(inside, error))
        {
            return Outcome::failure("there's no folder called " + mInside + " in it");
        }
        return Fetched{ mWork == Work::GET ? inside : std::string(), said.size() > 1 ? said[1] : std::string(), said.size() > 2 ? said[2] : std::string() };
    }
}
