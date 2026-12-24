#include "Files.h"

#include <algorithm>
#include <filesystem>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        // Whole ones, so that ".obj" doesn't have ".ob"
        bool hasEnding(std::string_view endings, const std::string& ending)
        {
            const std::string spaced = " " + std::string(endings) + " ";
            return !ending.empty() && spaced.find(" " + ending + " ") != std::string::npos;
        }
    }

    std::int64_t getFileTime(const std::string& path)
    {
        std::error_code error;
        const std::filesystem::file_time_type time = std::filesystem::last_write_time(path, error);
        return error ? 0 : (std::int64_t)time.time_since_epoch().count();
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
            if (it->is_regular_file(ignored) && hasEnding(endings, it->path().extension().string()))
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
