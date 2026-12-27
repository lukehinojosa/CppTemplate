#include "editor/PackageAddress.h"

#include <algorithm>
#include <cctype>
#include <filesystem>

#include <core/Assert.h>

#include "editor/ProjectFiles.h"

namespace editor
{
    namespace fs = std::filesystem;

    namespace
    {
        using Read = core::Result<PackageAddress>;
        constexpr const char* INSIDE = "?path=";

        // Such as git@github.com:ada/trees.git
        [[nodiscard]] bool isForSsh(const std::string& text)
        {
            const std::size_t at = text.find('@');
            const std::size_t colon = text.find(':');
            return text.starts_with("ssh://") || (at != std::string::npos && colon != std::string::npos && at > 0 && colon > at + 1 && text.find('/') > at && text.find("://") == std::string::npos);
        }

        // Nothing that Git or CMake could take for something else
        [[nodiscard]] bool isPlain(const std::string& text)
        {
            const auto isOdd = [](char letter) { return (unsigned char)letter < 32 || letter == '"' || letter == '|' || letter == '<' || letter == '>' || letter == ';' || letter == '\\' || letter == '`' || letter == '$'; };
            return !text.empty() && text.front() != '-' && text.find("::") == std::string::npos && std::none_of(text.begin(), text.end(), isOdd);
        }

        [[nodiscard]] bool isTag(const std::string& text)
        {
            return text.empty() || (text.front() != '-' && std::all_of(text.begin(), text.end(), [](char letter) { return std::isalnum((unsigned char)letter) != 0 || std::string_view("._-/").find(letter) != std::string_view::npos; }));
        }
    }

    std::string PackageAddress::write() const
    {
        CORE_ASSERT(!place.empty());
        CORE_ASSERT(kind == Kind::GIT || version.empty());
        return place + (inside.empty() ? "" : INSIDE + inside) + (version.empty() ? "" : "#" + version);
    }

    std::string PackageAddress::writeFrom(const std::string& folder, const std::string& around) const
    {
        const auto isInside = [&around](const std::string& path) { return !around.empty() && path.starts_with(around + "/"); };
        CORE_ASSERT(!folder.ends_with('/'));
        if (kind == Kind::LINK || !isInside(place) || !isInside(folder))
        {
            return write();
        }
        PackageAddress near = *this;
        near.place = fs::path(place).lexically_relative(folder).generic_string();
        CORE_ASSERT(!near.place.empty());
        return near.write();
    }

    Read PackageAddress::read(const std::string& text, const std::string& folder)
    {
        PackageAddress address;
        const std::size_t first = text.find_first_not_of(" \t\r\n\"");
        const std::size_t last = text.find_last_not_of(" \t\r\n\"/\\");
        address.place = first != std::string::npos && last != std::string::npos ? text.substr(first, last + 1 - first) : std::string();
        std::replace(address.place.begin(), address.place.end(), '\\', '/');
        const bool isWeb = address.place.find("://") != std::string::npos;
        const bool isSsh = isForSsh(address.place);
        const std::size_t hash = address.place.rfind('#');
        if (hash != std::string::npos && (isWeb || isSsh || address.place.substr(0, hash).find(".git") != std::string::npos))
        {
            address.version = address.place.substr(hash + 1);
            address.place.resize(hash);
        }
        const std::size_t inside = address.place.find(INSIDE);
        if (inside != std::string::npos)
        {
            std::string path = address.place.substr(inside + std::string_view(INSIDE).size());
            path.erase(0, std::min(path.find_first_not_of('/'), path.size()));
            address.inside = ProjectFiles::tidy(path);
            address.place.resize(inside);
            if (address.inside.empty())
            {
                return Read::failure("\"" + path + "\" isn't a folder inside it");
            }
        }
        if (!isPlain(address.place) || !isTag(address.version))
        {
            return Read::failure("\"" + text + "\" isn't where a package could be");
        }
        if (isWeb && !isSsh && !address.place.starts_with("https://"))
        {
            return Read::failure("only addresses that start with https:// are safe to get packages from");
        }
        const bool isFile = address.place.ends_with(".zip") || address.place.ends_with(".json");
        if (isWeb || isSsh)
        {
            address.kind = isFile && !isSsh ? Kind::LINK : Kind::GIT;
        }
        else
        {
            std::error_code error;
            const fs::path whole = fs::path(address.place).is_absolute() ? fs::path(address.place) : fs::path(folder) / address.place;
            address.place = fs::absolute(whole, error).lexically_normal().generic_string();
            address.kind = isFile ? Kind::ZIP : address.place.ends_with(".git") ? Kind::GIT : Kind::FOLDER;
        }
        CORE_ASSERT(!address.place.empty());
        return address.kind != Kind::GIT && !address.version.empty() ? Read::failure("only what's kept in Git has older versions to ask for") : Read(address);
    }
}
