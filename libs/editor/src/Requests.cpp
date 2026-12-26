#include "editor/Requests.h"

#include <algorithm>
#include <filesystem>
#include <functional>
#include <system_error>

#include <core/Assert.h>
#include <engine/Storage.h>
#include <objects/GameObject.h>
#include <objects/World.h>

#include "Files.h"
#include "editor/ProjectFiles.h"

namespace editor
{
    using Outcome = core::Result<bool>;

    namespace
    {
        constexpr const char* ENDING = ".request";
    }

    std::string Request::describe() const
    {
        const std::string name = std::filesystem::path(thing).stem().string();
        const std::string wanted = !text.empty() ? text : part.has_value() ? std::string(getLabel(*part).name) : std::string("something");
        CORE_ASSERT(!wanted.empty());
        return name.empty() ? wanted : startLarge(name) + ": " + wanted;
    }

    core::Data Request::write() const
    {
        core::Data data = core::Data::makeGroup();
        data.set("for", thing);
        data.set("part", part.has_value() ? std::string(getLabel(*part).name) : std::string());
        data.set("text", text);
        data.set("by", by.has_value() ? std::string(getLabel(*by).name) : std::string());
        data.set("at", at);
        data.set("answer", answer);
        CORE_ASSERT(data.has("for"));
        return data;
    }

    Request Request::read(const std::string& id, const core::Data& data)
    {
        CORE_ASSERT(!id.empty());
        return { .id = id, .thing = data.get("for").getText(), .part = findPart(data.get("part").getText()), .text = data.get("text").getText(), .by = findRole(data.get("by").getText()), .at = data.get("at").getText(), .answer = data.get("answer").getText() };
    }

    bool Requests::update()
    {
        std::uint64_t stamp = std::hash<std::string>()(mFiles.getFolder());
        std::vector<const ProjectFiles::Entry*> files;
        for (const ProjectFiles::Entry& entry : mFiles.getAll())
        {
            if (!entry.isFolder && entry.path.starts_with(FOLDER) && entry.path.ends_with(ENDING))
            {
                files.push_back(&entry);
                stamp = (stamp ^ std::hash<std::string>()(entry.path) ^ (std::uint64_t)entry.time) * 1099511628211u;
            }
        }
        if ((std::int64_t)stamp == mStamp)
        {
            return false;
        }
        mStamp = (std::int64_t)stamp;
        std::vector<std::pair<std::int64_t, Request>> found;
        for (const ProjectFiles::Entry* pEntry : files)
        {
            const core::Result<core::Data> data = core::Data::read(readWhole(mFiles.getFolder() + "/" + pEntry->path));
            if (data.isOk())
            {
                found.emplace_back(pEntry->time, Request::read(std::filesystem::path(pEntry->path).stem().string(), data.getValue()));
            }
        }
        std::stable_sort(found.begin(), found.end(), [](const std::pair<std::int64_t, Request>& one, const std::pair<std::int64_t, Request>& other) { return one.first < other.first; });
        mAll.clear();
        std::for_each(found.begin(), found.end(), [this](std::pair<std::int64_t, Request>& each) { mAll.push_back(std::move(each.second)); });
        CORE_ASSERT(mAll.size() <= files.size());
        return true;
    }

    const Request* Requests::find(const std::string& id) const
    {
        const auto it = std::find_if(mAll.begin(), mAll.end(), [&id](const Request& request) { return request.id == id; });
        CORE_ASSERT(it == mAll.end() || !it->id.empty());
        return it != mAll.end() ? &*it : nullptr;
    }

    std::vector<const Request*> Requests::list(const std::string& thing, Part part) const
    {
        std::vector<const Request*> found;
        for (const Request& request : mAll)
        {
            if (request.isFor(thing, part))
            {
                found.push_back(&request);
            }
        }
        CORE_ASSERT(found.size() <= mAll.size());
        return found;
    }

    core::Result<std::string> Requests::add(Request request)
    {
        using Added = core::Result<std::string>;
        if (!request.part.has_value() && request.text.empty())
        {
            return Added::failure("say what it is that's needed");
        }
        objects::World world; // As whatever is in one gets an Id that nothing else has
        request.id = objects::writeId(world.add("Request").getId());
        const Outcome written = change(request);
        CORE_ASSERT(!request.id.empty());
        return written.isOk() ? Added(request.id) : Added::failure(written.getError());
    }

    Outcome Requests::change(const Request& request)
    {
        CORE_ASSERT(!request.id.empty());
        if (mFiles.getFolder().empty() || !engine::writeText(findFile(request.id), request.write().write() + "\n"))
        {
            return Outcome::failure("couldn't write to the project's requests folder");
        }
        (void)mFiles.lookAgain();
        mStamp = 0;
        (void)update();
        CORE_ASSERT(find(request.id) != nullptr);
        return true;
    }

    Outcome Requests::remove(const std::string& id)
    {
        if (find(id) == nullptr)
        {
            return Outcome::failure("there's no request " + id);
        }
        std::error_code error;
        const bool isGone = std::filesystem::remove(findFile(id), error);
        CORE_ASSERT(isGone || getFileTime(findFile(id)) != 0 || error);
        (void)mFiles.lookAgain();
        (void)update();
        return isGone ? Outcome(true) : Outcome::failure("couldn't remove it from the project's requests folder");
    }

    std::string Requests::findFile(const std::string& id) const
    {
        CORE_ASSERT(!id.empty());
        return mFiles.getFolder() + "/" + findPath(id);
    }

    std::string Requests::findPath(const std::string& id)
    {
        CORE_ASSERT(!id.empty());
        return FOLDER + id + ENDING;
    }
}
