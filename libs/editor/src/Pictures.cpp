#include "Pictures.h"

#include <algorithm>
#include <cmath>
#include <filesystem>

#include <core/Assert.h>

namespace editor
{
    using Outcome = core::Result<core::Data>;

    std::string findPicturePath(const std::string& wanted)
    {
        std::filesystem::path path(wanted);
        if (path.extension().empty())
        {
            path += ".png";
        }
        CORE_ASSERT(path.has_extension());
        return path.extension() == ".png" ? path.generic_string() : std::string();
    }

    Outcome savePicture(engine::Image& picture, const std::string& path, int largest)
    {
        CORE_ASSERT(!path.empty());
        if (picture.isEmpty())
        {
            return Outcome::failure("there was nothing to take a picture of");
        }
        const int longest = std::max(picture.getWidth(), picture.getHeight());
        if (largest > 0 && longest > largest)
        {
            const float share = (float)largest / (float)longest;
            picture.resize(std::max(1, (int)std::lround((float)picture.getWidth() * share)), std::max(1, (int)std::lround((float)picture.getHeight() * share)));
        }
        std::error_code error;
        std::filesystem::create_directories(std::filesystem::path(path).parent_path(), error);
        if (!picture.save(path))
        {
            return Outcome::failure("couldn't write " + path);
        }
        core::Data data = core::Data::makeGroup();
        data.set("path", path);
        data.set("width", picture.getWidth());
        data.set("height", picture.getHeight());
        CORE_ASSERT(data.getCount() == 3);
        return data;
    }

    engine::Image makeSheet(std::span<const SheetPart> parts, int across)
    {
        constexpr int GAP = 4; // Pixels
        constexpr engine::Color BETWEEN = { 20, 21, 23, 255 };
        if (parts.empty() || !CORE_ASSERT(across > 0) || !CORE_ASSERT(!parts.front().picture.isEmpty()))
        {
            return {};
        }
        const int width = parts.front().picture.getWidth();
        const int labelled = parts.front().label.getHeight();
        const int height = parts.front().picture.getHeight() + labelled;
        const int count = (int)parts.size();
        const int rows = (count + across - 1) / across;
        engine::Image sheet(std::min(count, across) * (width + GAP) - GAP, rows * (height + GAP) - GAP, BETWEEN);
        for (int i = 0; i < count; i++)
        {
            const SheetPart& part = parts[(std::size_t)i];
            const int x = i % across * (width + GAP);
            const int y = i / across * (height + GAP);
            CORE_ASSERT(part.picture.getWidth() == width && part.label.getHeight() == labelled);
            sheet.paste(part.label, x, y);
            sheet.paste(part.picture, x, y + labelled);
        }
        return sheet;
    }
}
