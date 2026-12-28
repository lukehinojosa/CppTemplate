#include "engine/StartSettings.h"

#include <algorithm>
#include <array>
#include <iterator>

#include <core/Assert.h>

#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        using Kind = StartSetting::Kind;

        constexpr std::array<const char*, 4> FOVEATIONS = { "none", "low", "medium", "high" };

        std::vector<StartSetting> makeUsual()
        {
            return {
                { .key = "window.title",
                  .help = "What's at the top of the window, and what the game's saves are kept under",
                  .kind = Kind::TEXT,
                  .read = [](const GameConfig& config) { return core::Data(config.title); },
                  .write = [](GameConfig& config, const core::Data& data) { config.title = data.getText(); } },
                { .key = "window.width",
                  .help = "Of the window at first, in pixels",
                  .kind = Kind::WHOLE,
                  .least = 320.0,
                  .most = 7680.0,
                  .read = [](const GameConfig& config) { return core::Data(config.width); },
                  .write = [](GameConfig& config, const core::Data& data) { config.width = (int)data.getWhole(); } },
                { .key = "window.height",
                  .help = "Of the window at first, in pixels",
                  .kind = Kind::WHOLE,
                  .least = 240.0,
                  .most = 4320.0,
                  .read = [](const GameConfig& config) { return core::Data(config.height); },
                  .write = [](GameConfig& config, const core::Data& data) { config.height = (int)data.getWhole(); } },
                { .key = "scenes.global",
                  .help = "A scene file whose objects are there in every other scene, such as assets/global.scene",
                  .kind = Kind::TEXT,
                  .read = [](const GameConfig& config) { return core::Data(config.globalScene); },
                  .write = [](GameConfig& config, const core::Data& data) { config.globalScene = data.getText(); } },
                { .key = "physics.fixed_hz",
                  .help = "Physics steps per second, independent of the frame rate",
                  .kind = Kind::NUMBER,
                  .least = 10.0,
                  .most = 240.0,
                  .read = [](const GameConfig& config) { return core::Data(config.fixedHz); },
                  .write = [](GameConfig& config, const core::Data& data) { config.fixedHz = (double)data.getNumber(); } },
                { .key = "audio.master_volume",
                  .help = "Of everything, from 0 to 1",
                  .kind = Kind::NUMBER,
                  .least = 0.0,
                  .most = 1.0,
                  .read = [](const GameConfig& config) { return core::Data((double)config.masterVolume); },
                  .write = [](GameConfig& config, const core::Data& data) { config.masterVolume = (float)data.getNumber(); } },
                { .key = "debug.editor_link",
                  .help = "Lets the editor look into the game while it runs, over a developer's cable or on the same computer",
                  .read = [](const GameConfig& config) { return core::Data(config.editorLink); },
                  .write = [](GameConfig& config, const core::Data& data) { config.editorLink = data.getFlag(); } },
                { .key = "debug.frame_log",
                  .help = "Writes slow frames, and where their time went, to frame_log.txt beside the game",
                  .read = [](const GameConfig& config) { return core::Data(config.frameLog); },
                  .write = [](GameConfig& config, const core::Data& data) { config.frameLog = data.getFlag(); } },
            };
        }

        std::vector<StartSetting> makeForGraphics()
        {
            return {
                { .key = "graphics.quality",
                  .help = "How much detail to draw with, until the player chooses",
                  .kind = Kind::CHOICE,
                  .choices = { "low", "medium", "high" },
                  .read = [](const GameConfig& config) { return core::Data(std::string(getName(config.quality.level))); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality = makeQuality(findQualityLevel(data.getText(), config.quality.level)); } },
                { .key = "graphics.resolution",
                  .help = "Of the 3D scene each way, from 0.5 to 1. The GUI stays sharp.",
                  .kind = Kind::NUMBER,
                  .least = LOWEST_RESOLUTION,
                  .most = 1.0,
                  .read = [](const GameConfig& config) { return core::Data((double)config.quality.resolution); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.resolution = (float)data.getNumber(); } },
                { .key = "graphics.auto_resolution",
                  .help = "Draws the 3D scene less sharply while the graphics card can't keep up",
                  .read = [](const GameConfig& config) { return core::Data(config.quality.autoResolution); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.autoResolution = data.getFlag(); } },
                { .key = "graphics.upscaler",
                  .help = "Makes up what a lower resolution leaves out (Windows with Vulkan). A resolution of 0.67 goes well with it.",
                  .kind = Kind::CHOICE,
                  .choices = { "none", "automatic", "dlss", "xess", "fsr" },
                  .read = [](const GameConfig& config) { return core::Data(std::string(getName(config.quality.upscaler))); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.upscaler = findUpscaler(data.getText(), config.quality.upscaler); } },
                { .key = "graphics.shadow_pages",
                  .help = "How many pages shadows as fine as the screen may take, each 80 KB, or 0 for ordinary shadow maps (Vulkan)",
                  .kind = Kind::WHOLE,
                  .least = 0.0,
                  .most = 16384.0,
                  .read = [](const GameConfig& config) { return core::Data(config.quality.shadowPages); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.shadowPages = (int)data.getWhole(); } },
                { .key = "graphics.soft_shadows",
                  .help = "Shadows soften away from what casts them",
                  .read = [](const GameConfig& config) { return core::Data(config.quality.softShadows); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.softShadows = data.getFlag(); } },
                { .key = "graphics.rays",
                  .help = "Real light paths for shadows, reflections and bounced light, with our Vulkan renderer and a card made for it",
                  .read = [](const GameConfig& config) { return core::Data(config.quality.rays.hasShadows); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.rays = { .hasShadows = data.getFlag(), .hasReflections = data.getFlag(), .bounces = data.getFlag() ? Bounces::FINE : Bounces::AUTOMATIC }; } },
                { .key = "graphics.bounced_light",
                  .help = "Light that things throw onto each other, with our Vulkan renderer and a card made for it. Quick misses small shadows, and fine takes several times as long. Automatic is quick at high quality where there's no baked light.",
                  .kind = Kind::CHOICE,
                  .choices = { "none", "automatic", "quick", "fine" },
                  .read = [](const GameConfig& config) { return core::Data(std::string(getName(config.quality.rays.bounces))); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.rays.bounces = findBounces(data.getText(), config.quality.rays.bounces); } },
                { .key = "graphics.ray_reconstruction",
                  .help = "DLSS turns the grain of rays into light too, which is closest to real but takes longer",
                  .read = [](const GameConfig& config) { return core::Data(config.quality.rayReconstruction); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.rayReconstruction = data.getFlag(); } },
                { .key = "graphics.eye_rays",
                  .help = "How finely shadows and bounced light are followed for each eye of a headset",
                  .kind = Kind::NUMBER,
                  .least = 0.1,
                  .most = 1.0,
                  .read = [](const GameConfig& config) { return core::Data((double)config.quality.eyeRays); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.eyeRays = (float)data.getNumber(); } },
            };
        }

        std::vector<StartSetting> makeForHeadsets()
        {
            return {
                { .key = "vr.enabled",
                  .help = "Starts in a VR headset when one is connected (Windows), makes the Android app a VR one, or puts an Enter VR button on the page (web)",
                  .read = [](const GameConfig& config) { return core::Data(config.vr); },
                  .write = [](GameConfig& config, const core::Data& data) { config.vr = data.getFlag(); } },
                { .key = "vr.standing",
                  .help = "Puts the camera's position at the player's feet instead of their head",
                  .read = [](const GameConfig& config) { return core::Data(config.vrOrigin == HeadsetOrigin::STANDING); },
                  .write = [](GameConfig& config, const core::Data& data) { config.vrOrigin = data.getFlag() ? HeadsetOrigin::STANDING : HeadsetOrigin::SEATED; } },
                { .key = "vr.sharp_panel",
                  .help = "Menus as sharp as the headset's screens. Off saves a Quest about 1 ms a frame.",
                  .read = [](const GameConfig& config) { return core::Data(config.vrSharpPanel); },
                  .write = [](GameConfig& config, const core::Data& data) { config.vrSharpPanel = data.getFlag(); } },
                { .key = "vr.foveation",
                  .help = "For Quest apps: how much less finely to draw away from the middle. More is faster, but looks stepped there.",
                  .kind = Kind::CHOICE,
                  .choices = { "none", "low", "medium", "high" },
                  .read = [](const GameConfig& config) { return core::Data(std::string(FOVEATIONS[(std::size_t)config.quality.foveation])); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.foveation = findFoveation(data.getText(), config.quality.foveation); } },
                { .key = "vr.sharpening",
                  .help = "For Quest apps: sharpens the picture a little while sharp_panel is off, for about 0.2 ms a frame",
                  .read = [](const GameConfig& config) { return core::Data(config.quality.sharpening); },
                  .write = [](GameConfig& config, const core::Data& data) { config.quality.sharpening = data.getFlag(); } },
                { .key = "vr.space_warp",
                  .help = "For Quest apps: draws half as many frames, sharper, and the headset makes the rest",
                  .read = [](const GameConfig& config) { return core::Data(config.vrFillsFrames); },
                  .write = [](GameConfig& config, const core::Data& data) { config.vrFillsFrames = data.getFlag(); } },
                { .key = "vr.frame_rate",
                  .help = "For Quest apps and headsets in browsers: a fixed rate such as 72, or 0 for the highest there is",
                  .kind = Kind::NUMBER,
                  .least = 0.0,
                  .most = 120.0,
                  .read = [](const GameConfig& config) { return core::Data((double)config.vrFrameRate); },
                  .write = [](GameConfig& config, const core::Data& data) { config.vrFrameRate = (float)data.getNumber(); } },
            };
        }

        std::vector<StartSetting> makeAll()
        {
            std::vector<StartSetting> all = makeUsual();
            const std::vector<StartSetting> forGraphics = makeForGraphics();
            const std::vector<StartSetting> forHeadsets = makeForHeadsets();
            all.insert(all.end(), forGraphics.begin(), forGraphics.end());
            all.insert(all.end(), forHeadsets.begin(), forHeadsets.end());
            CORE_ASSERT(std::all_of(all.begin(), all.end(), [](const StartSetting& setting) { return setting.read != nullptr && setting.write != nullptr; }));
            CORE_ASSERT(std::all_of(all.begin(), all.end(), [](const StartSetting& setting) { return (setting.kind == Kind::CHOICE) != setting.choices.empty(); }));
            return all;
        }

        core::Data readOne(const core::Config& config, const StartSetting& setting, const core::Data& now)
        {
            const std::string key(setting.key);
            switch (setting.kind)
            {
                case Kind::FLAG: return core::Data(config.get(key, now.getFlag()));
                case Kind::WHOLE: return core::Data(config.get(key, (int)now.getWhole()));
                case Kind::NUMBER: return core::Data(config.get(key, now.getNumber()));
                case Kind::TEXT:
                case Kind::CHOICE: break;
            }
            CORE_ASSERT(!key.empty());
            return core::Data(config.get<std::string>(key, now.getText()));
        }
    }

    const std::vector<StartSetting>& getStartSettings()
    {
        static const std::vector<StartSetting> SETTINGS = makeAll();
        return SETTINGS;
    }

    const StartSetting* findStartSetting(std::string_view key)
    {
        const std::vector<StartSetting>& settings = getStartSettings();
        const auto it = std::find_if(settings.begin(), settings.end(), [key](const StartSetting& setting) { return setting.key == key; });
        CORE_ASSERT(it == settings.end() || !it->help.empty());
        return it != settings.end() ? &*it : nullptr;
    }

    void readStartSettings(const core::Config& config, GameConfig& settings)
    {
        for (const StartSetting& setting : getStartSettings()) // The quality comes before what it would change
        {
            setting.write(settings, readOne(config, setting, setting.read(settings)));
        }
        settings.controls.load(config);
        CORE_ASSERT(settings.width > 0);
        CORE_ASSERT(settings.fixedHz > 0.0);
    }

    core::Config loadStartSettings(const std::string& fileName, GameConfig& settings, const char* pVariable)
    {
        CORE_ASSERT(!fileName.empty());
        core::Config config;
        if (!config.load(core::Config::findFile(fileName, pVariable)))
        {
            logWarning("No settings file, so everything is at its default");
        }
        readStartSettings(config, settings);
        CORE_ASSERT(settings.height > 0);
        return config;
    }
}
