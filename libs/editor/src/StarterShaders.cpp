#include "StarterShaders.h"

#include "files/blank_gpu.h"
#include "files/blank_opengl.h"
#include "files/blank_source.h"
#include "files/comic_gpu.h"
#include "files/comic_opengl.h"
#include "files/comic_source.h"
#include "files/flock_gpu.h"
#include "files/flock_opengl.h"
#include "files/flock_source.h"
#include "files/galaxy_gpu.h"
#include "files/galaxy_opengl.h"
#include "files/galaxy_source.h"
#include "files/life_gpu.h"
#include "files/life_opengl.h"
#include "files/life_source.h"
#include "files/mist_gpu.h"
#include "files/mist_opengl.h"
#include "files/mist_source.h"
#include "files/monitor_gpu.h"
#include "files/monitor_opengl.h"
#include "files/monitor_source.h"
#include "files/night_vision_gpu.h"
#include "files/night_vision_opengl.h"
#include "files/night_vision_source.h"
#include "files/picture_gpu.h"
#include "files/picture_opengl.h"
#include "files/picture_source.h"
#include "files/points_gpu.h"
#include "files/points_opengl.h"
#include "files/points_source.h"
#include "files/ripples_gpu.h"
#include "files/ripples_opengl.h"
#include "files/ripples_source.h"
#include "files/waves_gpu.h"
#include "files/waves_opengl.h"
#include "files/waves_source.h"

#include <algorithm>
#include <array>
#include <filesystem>

#include <core/Assert.h>
#include <engine/ScreenShader.h>

namespace editor
{
    std::string StarterShader::getEnding() const
    {
        CORE_ASSERT(!name.empty());
        return isForCamera() ? engine::ScreenShader::ENDING : engine::SceneShader::ENDING;
    }

    std::span<const StarterShader> listStarterShaders()
    {
        using Kind = engine::SceneShader::Kind;
        static constexpr std::array<StarterShader, 12> ALL = { {
            { "blank", "Leaves the picture as it is, with notes on what a shader can use", files::BLANK_SOURCE, files::BLANK_OPENGL, files::BLANK_GPU },
            { "waves", "Everything sways, as when seen from under water", files::WAVES_SOURCE, files::WAVES_OPENGL, files::WAVES_GPU },
            { "monitor", "An old monitor, with its lines and stripes", files::MONITOR_SOURCE, files::MONITOR_OPENGL, files::MONITOR_GPU },
            { "night_vision", "As through goggles for the dark", files::NIGHT_VISION_SOURCE, files::NIGHT_VISION_OPENGL, files::NIGHT_VISION_GPU },
            { "comic", "Few colours, dots in the shadows and lines of ink", files::COMIC_SOURCE, files::COMIC_OPENGL, files::COMIC_GPU },
            { "mist", "What's further off fades into a colour", files::MIST_SOURCE, files::MIST_OPENGL, files::MIST_GPU },
            { "points", "Points in a ball that sway, with notes on what a shader can do with them", files::POINTS_SOURCE, files::POINTS_OPENGL, files::POINTS_GPU, Kind::POINTS },
            { "galaxy", "Stars that turn round a bright middle, in arms", files::GALAXY_SOURCE, files::GALAXY_OPENGL, files::GALAXY_GPU, Kind::POINTS },
            { "flock", "A flock that keeps together and flees from what it reacts to", files::FLOCK_SOURCE, files::FLOCK_OPENGL, files::FLOCK_GPU, Kind::POINTS },
            { "picture", "Rings that spread, with notes on how a shader paints a picture", files::PICTURE_SOURCE, files::PICTURE_OPENGL, files::PICTURE_GPU, Kind::PICTURE },
            { "ripples", "Water that ripples from rain and from what it reacts to", files::RIPPLES_SOURCE, files::RIPPLES_OPENGL, files::RIPPLES_GPU, Kind::PICTURE },
            { "life", "Cells that live or die by how many are around them", files::LIFE_SOURCE, files::LIFE_OPENGL, files::LIFE_GPU, Kind::PICTURE },
        } };
        return ALL;
    }

    const StarterShader* findStarterShader(std::string_view name)
    {
        const std::span<const StarterShader> all = listStarterShaders();
        const auto it = std::find_if(all.begin(), all.end(), [name](const StarterShader& starter) { return starter.name == name; });
        CORE_ASSERT(!all.empty());
        return it != all.end() ? &*it : nullptr;
    }

    std::vector<NewFile> writeStarter(const StarterShader& starter, const std::string& path)
    {
        const auto write = [&starter, &path](std::span<const unsigned char> bytes)
        {
            std::string text(bytes.begin(), bytes.end());
            const std::string old = std::string(starter.name) + starter.getEnding();
            const std::size_t place = text.substr(0, text.find('\n')).find(old);
            return place != std::string::npos ? text.replace(place, old.size(), std::filesystem::path(path).filename().string()) : text;
        };
        const std::vector<std::string> made = engine::ShaderFile::listMade(path);
        CORE_ASSERT(made.size() == 2);
        CORE_ASSERT(!starter.source.empty());
        return { { path, write(starter.source) }, { made.front(), write(starter.forOpenGL) }, { made.back(), write(starter.forOthers) } };
    }
}
