#pragma once

#include <string>

#include <core/Result.h>

namespace editor
{
    // Where a package, or a list of them, can be had: a folder, a .zip, or the address of either on the web, which may be
    // kept in Git. A version after a # and a folder inside it can be added, as in https://example.com/trees.git?path=/oak#1.2
    struct PackageAddress
    {
        enum class Kind
        {
            FOLDER,
            ZIP,
            LINK, // To a file, such as a .zip, on the web
            GIT
        };

        Kind kind = Kind::FOLDER;
        std::string place; // Without the rest
        std::string inside{}; // The folder in it, or empty for all of it
        std::string version{}; // Of Git's, or empty for the newest

        [[nodiscard]] bool isElsewhere() const { return kind == Kind::GIT || kind == Kind::LINK; }
        [[nodiscard]] bool isSamePlace(const PackageAddress& other) const { return kind == other.kind && place == other.place && inside == other.inside; }
        std::string write() const;
        // The same counted from a folder when both are inside another one, so that it works on everyone's computer
        std::string writeFrom(const std::string& folder, const std::string& around) const;
        // Folders and files are counted from that one, unless it's a whole path
        static core::Result<PackageAddress> read(const std::string& text, const std::string& folder);
    };
}
