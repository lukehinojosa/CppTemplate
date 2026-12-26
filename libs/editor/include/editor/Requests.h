#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

#include "Things.h"

namespace editor
{
    class ProjectFiles;

    // Something that one person asks another for, such as the sound of a footstep, or anything at all
    struct Request
    {
        std::string id; // The name of its file
        std::string thing{}; // The path of what it's for, or empty when that isn't there yet
        std::optional<Part> part{}; // Nothing for something else
        std::string text{};
        std::optional<Role> by{};
        std::string at{}; // The moment it's for, such as "walk:2,6"
        std::string answer{};

        [[nodiscard]] bool isFor(const std::string& path, Part wanted) const { return thing == path && part == wanted; }
        // A few words for a list
        std::string describe() const;
        core::Data write() const;
        static Request read(const std::string& id, const core::Data& data);
    };

    // Those of a project. Each is a small file in its requests folder, so that everyone who works on it sees them, and two
    // that are made at the same time never get in each other's way.
    class Requests
    {
    public:
        explicit Requests(ProjectFiles& files) : mFiles(files) {}

        // Where one is kept in the project
        static std::string findPath(const std::string& id);

        // Reads those that are new or have changed. Whether any have.
        [[nodiscard]] bool update();
        const std::vector<Request>& getAll() const { return mAll; }
        const Request* find(const std::string& id) const;
        std::vector<const Request*> list(const std::string& thing, Part part) const;

        // Gives the Id
        [[nodiscard]] core::Result<std::string> add(Request request);
        [[nodiscard]] core::Result<bool> change(const Request& request);
        [[nodiscard]] core::Result<bool> remove(const std::string& id);

        static constexpr const char* FOLDER = "requests/";

    private:
        std::string findFile(const std::string& id) const;

        ProjectFiles& mFiles;
        std::vector<Request> mAll;
        std::int64_t mStamp = 0; // Of all of them, when they were read
    };
}
