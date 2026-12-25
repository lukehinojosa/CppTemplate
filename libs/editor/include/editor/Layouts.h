#pragma once

#include <string>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

namespace editor
{
    // Where every window is, kept by name in a folder with a file for each
    class Layouts
    {
    public:
        explicit Layouts(std::string folder);

        // In alphabetical order
        std::vector<std::string> getNames() const;
        // Replaces one that has the name already
        core::Result<core::Data> save(const std::string& name, const core::Data& layout) const;
        core::Result<core::Data> load(const std::string& name) const;
        core::Result<core::Data> remove(const std::string& name) const;

        // Whether a file can be called that everywhere
        [[nodiscard]] static bool isNameFine(const std::string& name);

    private:
        std::string getPath(const std::string& name) const;

        std::string mFolder;
    };

    // The same places, as ImGui writes them, with every window that's outside the editor's own moved by that much
    std::string moveOutside(const std::string& places, int right, int down);
}
