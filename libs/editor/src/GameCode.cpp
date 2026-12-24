#include "editor/GameCode.h"

#include <algorithm>
#include <filesystem>
#include <iterator>
#include <utility>

#include <core/Assert.h>
#include <engine/RunGame.h>

namespace editor
{
    namespace
    {
        // When a file was last written to, or nought if it isn't there
        std::int64_t getTime(const std::string& path)
        {
            std::error_code error;
            const std::filesystem::file_time_type time = std::filesystem::last_write_time(path, error);
            return error ? 0 : (std::int64_t)time.time_since_epoch().count();
        }
    }

    void GameCode::open(const std::string& copies, const std::string& engine)
    {
        CORE_ASSERT(!copies.empty());
        CORE_ASSERT(mLoaded.empty());
        mCopies = copies;
        mEngine = engine;
        mEngineTime = getTime(engine);
        std::error_code error;
        std::filesystem::directory_iterator it(copies, error);
        // Bounded: by how many files there are
        while (!error && it != std::filesystem::directory_iterator())
        {
            std::error_code ignored; // Another editor may be using it
            std::filesystem::remove(it->path(), ignored);
            it.increment(error);
        }
    }

    // Named by when it was built, so each build has its own
    std::string GameCode::findCopy(const std::string& library) const
    {
        CORE_ASSERT(!mCopies.empty());
        const std::filesystem::path path(library);
        CORE_ASSERT(path.has_filename());
        return mCopies + "/" + path.stem().string() + "-" + std::to_string(getTime(library)) + path.extension().string();
    }

    bool GameCode::isNewest(const std::string& library) const
    {
        CORE_ASSERT(!library.empty());
        return mpUsed != nullptr && mpUsed->path == findCopy(library);
    }

    core::Result<bool> GameCode::load(const std::string& library)
    {
        clear();
        if (getTime(library) == 0)
        {
            return core::Result<bool>::failure(library + " isn't there, so it has to be built first");
        }
        if (getTime(mEngine) != mEngineTime)
        {
            return core::Result<bool>::failure("the engine has been built again since the editor started, so close the editor and open it again");
        }
        const std::string copy = findCopy(library);
        const auto it = std::find_if(mLoaded.begin(), mLoaded.end(), [&copy](const std::unique_ptr<Loaded>& pLoaded) { return pLoaded->path == copy; });
        if (it != mLoaded.end())
        {
            mpUsed = it->get();
            return true;
        }
        std::error_code error;
        std::filesystem::create_directories(mCopies, error);
        std::filesystem::copy_file(library, copy, std::filesystem::copy_options::skip_existing, error);
        std::vector<WindowMaker>& makers = editor::getWindowMakers();
        const std::size_t before = makers.size();
        const core::Result<engine::CodeLibrary> read = engine::CodeLibrary::load(copy);
        if (!read.isOk())
        {
            return core::Result<bool>::failure(read.getError());
        }
        std::unique_ptr<Loaded> pLoaded = std::make_unique<Loaded>();
        pLoaded->path = copy;
        pLoaded->library = read.getValue();
        const auto added = makers.begin() + (std::ptrdiff_t)before; // By the library's own windows, as it was loaded
        pLoaded->makers.assign(std::make_move_iterator(added), std::make_move_iterator(makers.end()));
        makers.erase(added, makers.end());
        mLoaded.push_back(std::move(pLoaded));
        mpUsed = mLoaded.back().get();
        CORE_ASSERT(isLoaded());
        return true;
    }

    void GameCode::clear()
    {
        mpUsed = nullptr;
        mFound = nullptr;
    }

    engine::GameMaker GameCode::findGame()
    {
        mFound = nullptr;
        if (!CORE_ASSERT(isLoaded()))
        {
            return mFound;
        }
        engine::enterGameFolder();
        engine::setGameHost(this);
        const bool isFine = mpUsed->library.runMain();
        engine::setGameHost(nullptr);
        if (!isFine)
        {
            mFound = nullptr;
        }
        CORE_ASSERT(engine::getGameHost() == nullptr);
        return std::exchange(mFound, nullptr);
    }

    void GameCode::run(const engine::GameMaker& makeGame)
    {
        CORE_ASSERT(makeGame != nullptr);
        CORE_ASSERT(isLoaded());
        mFound = makeGame;
    }

    const std::vector<WindowMaker>& GameCode::getWindowMakers() const
    {
        static const std::vector<WindowMaker> NOTHING;
        return mpUsed != nullptr ? mpUsed->makers : NOTHING;
    }
}
