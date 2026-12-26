#include "editor/Originals.h"

#include <filesystem>
#include <utility>

#include <core/Assert.h>
#include <core/Data.h>
#include <engine/Storage.h>
#include <engine/Tools.h>

#include "Files.h"

namespace editor
{
    void Originals::open(const std::string& file)
    {
        CORE_ASSERT(!file.empty());
        mFile = file;
        mAll.clear();
        mChanging.clear();
        std::error_code error;
        const core::Result<core::Data> read = std::filesystem::exists(file, error) ? engine::readData(file) : core::Result<core::Data>(core::Data::makeList());
        const core::Data all = read.isOk() ? read.getValue() : core::Data::makeList();
        for (std::size_t i = 0; i < all.getCount(); i++)
        {
            const core::Data& each = all.at(i);
            const std::string path = each.get("path").getText();
            if (!path.empty())
            {
                // As text, since a number in such a file isn't exact enough
                mAll[path] = { each.get("from").getText(), std::strtoll(each.get("time").getText().c_str(), nullptr, 10), each.get("contents").getText() };
            }
        }
        CORE_ASSERT(mAll.size() <= all.getCount());
    }

    void Originals::save() const
    {
        core::Data all = core::Data::makeList();
        for (const std::pair<const std::string, Original>& each : mAll)
        {
            core::Data data = core::Data::makeGroup();
            data.set("path", each.first);
            data.set("from", each.second.from);
            data.set("time", std::to_string(each.second.time));
            data.set("contents", each.second.contents);
            all.add(std::move(data));
        }
        CORE_ASSERT(all.getCount() == mAll.size());
        if (!mFile.empty() && !engine::writeText(mFile, all.write() + "\n"))
        {
            engine::logWarning("EDITOR: couldn't write %s, so files may stop following their originals", mFile.c_str());
        }
    }

    void Originals::follow(const std::string& path, const std::string& from)
    {
        CORE_ASSERT(!path.empty());
        CORE_ASSERT(!from.empty());
        mAll[path] = { from };
        noteCopied(path);
    }

    void Originals::noteCopied(const std::string& path)
    {
        const auto it = mAll.find(path);
        if (!CORE_ASSERT(it != mAll.end()))
        {
            return;
        }
        it->second.time = getFileTime(it->second.from);
        it->second.contents = describeContents(it->second.from);
        mChanging.erase(path);
        save();
        CORE_ASSERT(find(path) != nullptr);
    }

    bool Originals::stop(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        const bool wasFollowed = mAll.erase(path) > 0;
        mChanging.erase(path);
        if (wasFollowed)
        {
            save();
        }
        CORE_ASSERT(find(path) == nullptr);
        return wasFollowed;
    }

    const Originals::Original* Originals::find(const std::string& path) const
    {
        const auto it = mAll.find(path);
        CORE_ASSERT(it == mAll.end() || !it->second.from.empty());
        return it != mAll.end() ? &it->second : nullptr;
    }

    void Originals::noteMoved(const std::string& from, const std::string& to)
    {
        std::map<std::string, Original> moved;
        CORE_ASSERT(!from.empty() && !to.empty());
        for (std::pair<const std::string, Original>& each : mAll)
        {
            moved[renamePath(each.first, from, to)] = std::move(each.second);
        }
        CORE_ASSERT(moved.size() <= mAll.size());
        mAll = std::move(moved);
        mChanging.clear();
        save();
    }

    void Originals::noteRemoved(const std::string& path)
    {
        CORE_ASSERT(!path.empty());
        const std::size_t before = mAll.size();
        std::erase_if(mAll, [&path](const std::pair<const std::string, Original>& each) { return each.first == path || each.first.starts_with(path + "/"); });
        if (mAll.size() != before)
        {
            save();
        }
        CORE_ASSERT(find(path) == nullptr);
    }

    std::vector<std::string> Originals::update(float dt)
    {
        constexpr float LOOK_SECONDS = 0.7f;
        CORE_ASSERT(dt >= 0.0f);
        mSinceLook += dt;
        return mSinceLook >= LOOK_SECONDS ? lookAgain() : std::vector<std::string>();
    }

    std::vector<std::string> Originals::lookAgain()
    {
        std::vector<std::string> saved;
        mSinceLook = 0.0f;
        for (const std::pair<const std::string, Original>& each : mAll)
        {
            const std::int64_t time = getFileTime(each.second.from);
            if (time == 0 || time == each.second.time) // It may be on a drive that isn't there right now
            {
                continue;
            }
            const auto changing = mChanging.find(each.first);
            if (changing == mChanging.end() || changing->second != time)
            {
                mChanging[each.first] = time;
                continue;
            }
            saved.push_back(each.first);
        }
        CORE_ASSERT(saved.size() <= mAll.size());
        return saved;
    }
}
