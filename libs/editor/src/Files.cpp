#include "Files.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <filesystem>
#include <memory>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        struct CloseFile
        {
            void operator()(std::FILE* pFile) const
            {
                CORE_ASSERT(std::fclose(pFile) == 0);
            }
        };
    }

    bool hasEnding(const std::string& path, std::string_view endings)
    {
        CORE_ASSERT(endings.empty() || endings.front() == '.');
        // Bounded: each time takes another ending
        while (!endings.empty())
        {
            const std::size_t space = std::min(endings.find(' '), endings.size());
            if (space > 0 && path.ends_with(endings.substr(0, space)))
            {
                return true;
            }
            endings.remove_prefix(std::min(space + 1, endings.size()));
        }
        return false;
    }

    std::int64_t getFileTime(const std::string& path)
    {
        std::error_code error;
        const std::filesystem::file_time_type time = std::filesystem::last_write_time(path, error);
        return error ? 0 : (std::int64_t)time.time_since_epoch().count();
    }

    std::string readWhole(const std::string& path)
    {
        std::string text;
        const std::unique_ptr<std::FILE, CloseFile> pFile(std::fopen(path.c_str(), "rb"));
        std::error_code error;
        const std::uintmax_t size = std::filesystem::file_size(path, error);
        CORE_ASSERT(!path.empty());
        if (pFile == nullptr || error)
        {
            return text;
        }
        text.resize((std::size_t)size);
        text.resize(std::fread(text.data(), 1, text.size(), pFile.get()));
        CORE_ASSERT(text.size() <= size);
        return text;
    }

    std::string describeContents(const std::string& path)
    {
        const std::string bytes = readWhole(path);
        if (bytes.empty())
        {
            return {};
        }
        std::uint64_t mixed = 14695981039346656037ull;
        for (const char byte : bytes)
        {
            mixed = (mixed ^ (unsigned char)byte) * 1099511628211ull;
        }
        std::array<char, 20> text{};
        const int length = std::snprintf(text.data(), text.size(), "%016llx", (unsigned long long)mixed);
        CORE_ASSERT(length == 16);
        return std::string(text.data(), 16);
    }

    std::string renamePath(const std::string& path, const std::string& from, const std::string& to)
    {
        CORE_ASSERT(!from.empty());
        CORE_ASSERT(!from.ends_with('/') && !to.ends_with('/'));
        const bool isInside = path.starts_with(from + "/");
        return path == from || isInside ? to + path.substr(from.size()) : path;
    }

    std::string renameInText(const std::string& text, const std::string& from, const std::string& to)
    {
        CORE_ASSERT(!from.empty());
        const std::string wanted = "\"" + from;
        std::string renamed;
        std::size_t at = 0;
        // Bounded: each time goes past another place that names it
        while (at < text.size())
        {
            const std::size_t found = std::min(text.find(wanted, at), text.size());
            const std::size_t end = std::min(found + wanted.size(), text.size());
            const bool isWhole = end < text.size() && (text[end] == '"' || text[end] == '/');
            renamed.append(text, at, found - at);
            renamed += isWhole ? "\"" + to : text.substr(found, end - found);
            at = end;
        }
        CORE_ASSERT(!renamed.empty() || text.empty());
        return renamed;
    }

    core::Data renameFile(const core::Data& data, const std::string& from, const std::string& to)
    {
        const std::string text = data.write(false);
        const std::string renamed = renameInText(text, from, to);
        const core::Result<core::Data> read = renamed != text ? core::Data::read(renamed) : core::Result<core::Data>(data);
        CORE_ASSERT(read.isOk());
        CORE_ASSERT(!text.empty());
        return read.isOk() ? read.getValue() : data;
    }

    std::vector<std::string> findFiles(const std::string& folder, std::string_view endings)
    {
        constexpr std::size_t MOST = 10000;
        CORE_ASSERT(!folder.empty());
        std::vector<std::string> files;
        std::error_code error;
        std::filesystem::recursive_directory_iterator it(folder, std::filesystem::directory_options::skip_permission_denied, error);
        // Bounded: by how many files there are, and by MOST
        while (!error && it != std::filesystem::recursive_directory_iterator() && files.size() < MOST)
        {
            std::error_code ignored;
            if (it->is_regular_file(ignored) && hasEnding(it->path().string(), endings))
            {
                files.push_back(it->path().lexically_relative(folder).generic_string());
            }
            it.increment(error);
        }
        std::sort(files.begin(), files.end());
        CORE_ASSERT(files.size() <= MOST);
        return files;
    }
}
