#include "StarterShaders.h"

#include "files/blank_gpu.h"
#include "files/blank_opengl.h"
#include "files/blank_source.h"
#include "files/comic_gpu.h"
#include "files/comic_opengl.h"
#include "files/comic_source.h"
#include "files/mist_gpu.h"
#include "files/mist_opengl.h"
#include "files/mist_source.h"
#include "files/monitor_gpu.h"
#include "files/monitor_opengl.h"
#include "files/monitor_source.h"
#include "files/night_vision_gpu.h"
#include "files/night_vision_opengl.h"
#include "files/night_vision_source.h"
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
    std::span<const StarterShader> listStarterShaders()
    {
        static constexpr std::array<StarterShader, 6> ALL = { {
            { "blank", "Leaves the picture as it is, with notes on what a shader can use", files::BLANK_SOURCE, files::BLANK_OPENGL, files::BLANK_GPU },
            { "waves", "Everything sways, as when seen from under water", files::WAVES_SOURCE, files::WAVES_OPENGL, files::WAVES_GPU },
            { "monitor", "An old monitor, with its lines and stripes", files::MONITOR_SOURCE, files::MONITOR_OPENGL, files::MONITOR_GPU },
            { "night_vision", "As through goggles for the dark", files::NIGHT_VISION_SOURCE, files::NIGHT_VISION_OPENGL, files::NIGHT_VISION_GPU },
            { "comic", "Few colours, dots in the shadows and lines of ink", files::COMIC_SOURCE, files::COMIC_OPENGL, files::COMIC_GPU },
            { "mist", "What's further off fades into a colour", files::MIST_SOURCE, files::MIST_OPENGL, files::MIST_GPU },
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
            const std::string old = std::string(starter.name) + engine::ScreenShader::ENDING;
            const std::size_t place = text.substr(0, text.find('\n')).find(old);
            return place != std::string::npos ? text.replace(place, old.size(), std::filesystem::path(path).filename().string()) : text;
        };
        const std::vector<std::string> made = engine::ScreenShader::listMade(path);
        CORE_ASSERT(made.size() == 2);
        CORE_ASSERT(!starter.source.empty());
        return { { path, write(starter.source) }, { made.front(), write(starter.forOpenGL) }, { made.back(), write(starter.forOthers) } };
    }
}
