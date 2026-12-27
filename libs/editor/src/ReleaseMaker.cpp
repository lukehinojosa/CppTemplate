#include "editor/ReleaseMaker.h"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <thread>

#include <core/Assert.h>
#include <core/Platform.h>

#include "Files.h"

namespace editor
{
    namespace
    {
        namespace fs = std::filesystem;

        std::string findBuildFolder(const Workplace& workplace, const ReleaseMaker::Platform& platform)
        {
            CORE_ASSERT(!workplace.folder.empty());
            CORE_ASSERT(!platform.preset.empty());
            return workplace.folder + "/build/" + std::string(platform.preset);
        }

        std::string findNewest(const std::string& folder)
        {
            std::string newest;
            std::int64_t time = 0;
            CORE_ASSERT(!folder.empty());
            for (const std::string& name : findFiles(folder, ".zip .gz"))
            {
                const std::string file = std::string(folder).append("/").append(name);
                const std::int64_t its = getFileTime(file);
                if (newest.empty() || its > time)
                {
                    newest = file;
                    time = its;
                }
            }
            return newest;
        }
    }

    const std::vector<ReleaseMaker::Platform>& ReleaseMaker::getPlatforms()
    {
        constexpr std::string_view PRESET = core::IS_WINDOWS ? "windows-package-vulkan" : "package-vulkan";
        constexpr std::string_view LABEL = core::IS_WINDOWS ? "Windows" : "Linux";
        static const std::vector<Platform> PLATFORMS = {
            { "computer", LABEL, "A folder with the game in it, packed into one file", PRESET, false },
            { "web", "Web page", "To unpack on a site, or to upload to one such as itch.io", "web", false },
            { "quest", "Quest and Android", "An app, drawn with OpenGL ES", "android-opengl", true },
            { "quest-vulkan", "Quest and Android with Vulkan", "An app, drawn with our own Vulkan renderer", "android-vulkan", true },
        };
        return PLATFORMS;
    }

    const ReleaseMaker::Platform* ReleaseMaker::find(std::string_view name)
    {
        const std::vector<Platform>& platforms = getPlatforms();
        const auto it = std::find_if(platforms.begin(), platforms.end(), [name](const Platform& platform) { return platform.name == name; });
        CORE_ASSERT(!platforms.empty());
        return it != platforms.end() ? &*it : nullptr;
    }

    bool ReleaseMaker::isReady(const Workplace& workplace, const Platform& platform)
    {
        std::error_code error;
        return fs::exists(findBuildFolder(workplace, platform) + "/build.ninja", error);
    }

    std::vector<Builder::Step> ReleaseMaker::plan(const Workplace& workplace, const Project& project, const Platform& platform)
    {
        CORE_ASSERT(!workplace.cmake.empty());
        CORE_ASSERT(!project.target.empty());
        std::vector<Builder::Step> steps;
        if (!isReady(workplace, platform))
        {
            steps.push_back({ workplace.cmake, "-S", workplace.folder, "--preset", std::string(platform.preset) });
            if (!workplace.ninja.empty())
            {
                steps.back().push_back("-DCMAKE_MAKE_PROGRAM=" + workplace.ninja);
            }
        }
        // Fewer at once than the computer can do, so that the editor stays quick
        const unsigned int jobs = std::max(1u, std::thread::hardware_concurrency() / 2);
        const std::string target = project.target + (platform.isApp ? "_apk" : "_package");
        steps.push_back({ workplace.cmake, "--build", findBuildFolder(workplace, platform), "--target", target, "--parallel", std::to_string(jobs) });
        return steps;
    }

    bool ReleaseMaker::start(const Workplace& workplace, const Project& project, const Platform& platform)
    {
        if (isBusy() || workplace.cmake.empty())
        {
            return false;
        }
        const std::string folder = findBuildFolder(workplace, platform);
        const std::string inside = fs::path(project.folder).lexically_relative(workplace.folder).generic_string();
        CORE_ASSERT(!inside.empty());
        mMade.clear();
        mpPlatform = &platform;
        mPlace = platform.isApp ? folder + "/" + inside + "/" + project.target + ".apk" : folder + "/packages";
        const bool isStarted = mBuilder.start(workplace, plan(workplace, project, platform));
        CORE_ASSERT(isStarted == isBusy());
        return isStarted;
    }

    void ReleaseMaker::stop()
    {
        mBuilder.stop();
        CORE_ASSERT(!isBusy());
    }

    Builder::State ReleaseMaker::update(LogKeeper& log)
    {
        const Builder::State state = mBuilder.update(log);
        if (state == Builder::State::BUILT)
        {
            CORE_ASSERT(mpPlatform != nullptr);
            CORE_ASSERT(!mPlace.empty());
            mMade = mpPlatform->isApp ? mPlace : findNewest(mPlace);
        }
        return state;
    }
}
