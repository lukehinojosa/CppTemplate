#include <algorithm>
#include <array>
#include <cctype>
#include <charconv>
#include <string>
#include <utility>
#include <vector>

#include <raylib.h>

#include <core/Assert.h>
#include <core/Platform.h>

#include "Platform.h"
#include "engine/Game.h"
#include "engine/Graphics.h"
#include "engine/RunGame.h"

// The settings every game has: what they can be, and putting them to use
namespace engine
{
    namespace
    {
        constexpr int FRAME_RATES[] = { 30, 60, 120, 144, 240 };
        constexpr float LEAST_VIEW = 30.0f; // Degrees
        constexpr float MOST_VIEW = 100.0f;
        constexpr float PAGE_SECONDS = 1.0f; // For the browser to do as it was asked
        constexpr const char* SCREENS_OWN = "screen";
        // How loud the player has each group of sounds
        constexpr std::array<std::pair<SoundGroup, const char*>, SOUND_GROUPS> LEVELS = { {
            { SoundGroup::EFFECTS, setting::EFFECTS },
            { SoundGroup::VOICES, setting::VOICES },
            { SoundGroup::SURROUNDINGS, setting::SURROUNDINGS },
            { SoundGroup::MENUS, setting::MENU_SOUNDS },
        } };

        // Games being made share a folder, so each needs a file of its own
        std::string makeFileName(const std::string& title)
        {
            std::string name;
            for (const char letter : title)
            {
                name += std::isalnum((unsigned char)letter) != 0 ? (char)std::tolower((unsigned char)letter) : '_';
            }
            CORE_ASSERT(name.size() == title.size());
            return name + "_settings.json";
        }

        void addFrameRates(Settings& settings, int usual)
        {
            std::vector<Settings::Option> options = { { SCREENS_OWN, "Match screen" } };
            int choice = 0;
            bool isThere = usual <= 0;
            CORE_ASSERT(usual >= 0);
            for (const int rate : FRAME_RATES)
            {
                // The game's own goes in its place among the rest
                if (!isThere && usual <= rate)
                {
                    choice = (int)options.size();
                    isThere = true;
                    if (usual < rate)
                    {
                        options.push_back({ std::to_string(usual), std::to_string(usual) });
                    }
                }
                options.push_back({ std::to_string(rate), std::to_string(rate) });
            }
            if (!isThere)
            {
                choice = (int)options.size();
                options.push_back({ std::to_string(usual), std::to_string(usual) });
            }
            CORE_ASSERT((std::size_t)choice < options.size());
            settings.addChoice(setting::FRAME_RATE, std::move(options), choice);
        }

        int readFrameRate(const Settings& settings)
        {
            const std::string& name = settings.getChoiceName(setting::FRAME_RATE);
            int rate = 0;
            const std::from_chars_result read = std::from_chars(name.data(), name.data() + name.size(), rate);
            CORE_ASSERT(rate >= 0);
            return read.ec == std::errc() ? rate : 0;
        }

        int findOption(const std::vector<Settings::Option>& options, Upscaler upscaler)
        {
            const auto it = std::find_if(options.begin(), options.end(), [upscaler](const Settings::Option& option) { return option.name == getName(upscaler); });
            CORE_ASSERT(options.size() >= 2);
            CORE_ASSERT(options[1].name == getName(Upscaler::AUTOMATIC));
            return it != options.end() ? (int)(it - options.begin()) : 1; // One that isn't for this card is left to be chosen
        }

        // Only those that may work here, which can't be told until there's a window
        void addUpscalers(Settings& settings, Upscaler usual)
        {
            constexpr std::array<const char*, graphics::UPSCALER_KINDS> LABELS = { "DLSS", "XeSS", "FSR" };
            std::vector<Settings::Option> options = { { getName(Upscaler::NONE), "Off" }, { getName(Upscaler::AUTOMATIC), "Automatic" } };
            for (std::size_t i = 0; i < LABELS.size(); i++)
            {
                if (graphics::mayUpscale((graphics::UpscalerKind)i))
                {
                    options.push_back({ getName((Upscaler)((std::size_t)Upscaler::DLSS + i)), LABELS[i] });
                }
            }
            CORE_ASSERT(IsWindowReady());
            CORE_ASSERT(options.size() <= LABELS.size() + 2);
            if (options.size() > 2)
            {
                const int choice = findOption(options, usual);
                settings.addChoice(setting::UPSCALER, std::move(options), choice);
            }
        }

        Upscaler readUpscaler(const Settings& settings, Upscaler otherwise)
        {
            return settings.has(setting::UPSCALER) ? findUpscaler(settings.getChoiceName(setting::UPSCALER), otherwise) : otherwise;
        }

        void addWindowModes(Settings& settings, WindowMode usual)
        {
            std::vector<Settings::Option> options = { { "window", "Windowed" }, { "borderless", core::IS_WEB ? "Fullscreen" : "Borderless" } };
            if (!core::IS_WEB)
            {
                options.push_back({ "fullscreen", "Fullscreen" });
            }
            CORE_ASSERT(usual <= WindowMode::FULLSCREEN);
            settings.addChoice(setting::WINDOW_MODE, std::move(options), core::IS_WEB ? 0 : (int)usual);
        }
    }

    void enterGameFolder()
    {
        platform::enterGameFolder();
    }

    void Game::startSettings()
    {
        CORE_ASSERT(IsWindowReady() == mIsHosted);
        CORE_ASSERT(!mConfig.title.empty());
        platform::setGameName(mConfig.maker, mConfig.title);
        mSettings.open(mConfig.keepsSettings ? makeFileName(mConfig.title) : std::string());
        const bool ownsWindow = !mIsHosted;
        if (ownsWindow && platform::canFillScreen())
        {
            addWindowModes(mSettings, mConfig.windowMode);
        }
        if (ownsWindow && !core::IS_WEB && !core::IS_ANDROID)
        {
            addFrameRates(mSettings, mConfig.targetFps);
            mConfig.targetFps = readFrameRate(mSettings);
        }
        mUsedLevel = (int)mConfig.quality.level;
        mSettings.addChoice(setting::QUALITY, { { "low", "Low" }, { "medium", "Medium" }, { "high", "High" } }, mUsedLevel);
        mSettings.addNumber(setting::RESOLUTION, { LOWEST_RESOLUTION, 1.0f, 0.05f, true }, mConfig.quality.resolution);
        mSettings.addNumber(setting::FIELD_OF_VIEW, { std::min(LEAST_VIEW, mConfig.fieldOfView), std::max(MOST_VIEW, mConfig.fieldOfView), 1.0f }, mConfig.fieldOfView);
        mSettings.addNumber(setting::VOLUME, { 0.0f, 1.0f, 0.05f, true }, mConfig.masterVolume);
        mSettings.addNumber(setting::MUSIC, { 0.0f, 1.0f, 0.05f, true }, 1.0f);
        for (const std::pair<SoundGroup, const char*>& level : LEVELS)
        {
            mSettings.addNumber(level.second, { 0.0f, 1.0f, 0.05f, true }, 1.0f);
        }
        mSettings.addNumber(setting::RUMBLE, { 0.0f, 1.0f, 0.05f, true }, 1.0f);
    }

    void Game::updateSettings(float dt)
    {
        CORE_ASSERT(IsWindowReady());
        CORE_ASSERT(dt >= 0.0f);
        mSettings.update(dt);
        if (core::IS_WEB)
        {
            followPage(dt);
        }
        const bool isAltHeld = IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT);
        if (mConfig.altEnter && !core::IS_WEB && isAltHeld && IsKeyPressed(KEY_ENTER))
        {
            const int window = (int)WindowMode::WINDOW;
            mSettings.setChoice(setting::WINDOW_MODE, mSettings.getChoice(setting::WINDOW_MODE) == window ? mFillingMode : window);
        }
        if (mSettings.getVersion() == mSettingsVersion)
        {
            return;
        }
        if (mSettingsVersion == 0)
        {
            // Monitors can't be listed until there's a window
            std::vector<Settings::Option> monitors;
            for (const std::string& name : platform::monitors())
            {
                monitors.push_back({ name, name });
            }
            if (!monitors.empty() && !mIsHosted)
            {
                mSettings.addChoice(setting::MONITOR, std::move(monitors), 0);
            }
            addUpscalers(mSettings, mConfig.quality.upscaler);
            mUsedWindowMode = core::IS_WEB ? mSettings.getChoice(setting::WINDOW_MODE) : (int)WindowMode::WINDOW;
        }
        mAudio.setMasterVolume(mSettings.getNumber(setting::VOLUME));
        mAudio.setMusicLevel(mSettings.getNumber(setting::MUSIC));
        for (const std::pair<SoundGroup, const char*>& level : LEVELS)
        {
            mAudio.setLevel(level.first, mSettings.getNumber(level.second));
        }
        mInput.setRumbleStrength(mSettings.getNumber(setting::RUMBLE));
        applyQuality();
        applyWindow();
        mSettingsVersion = mSettings.getVersion();
    }

    void Game::applyWindow()
    {
        if (mIsHosted)
        {
            return;
        }
        const int monitor = mSettings.getChoice(setting::MONITOR);
        if (monitor != mUsedMonitor)
        {
            moveToMonitor(monitor);
            mUsedMonitor = monitor;
        }
        const int mode = mSettings.getChoice(setting::WINDOW_MODE);
        CORE_ASSERT(mode >= 0 && mode <= (int)WindowMode::FULLSCREEN);
        if (mode != mUsedWindowMode)
        {
            setWindowMode((WindowMode)mode);
            mUsedWindowMode = mode;
        }
        mFillingMode = mode != (int)WindowMode::WINDOW ? mode : mFillingMode;
        if (mSettings.has(setting::FRAME_RATE))
        {
            useFrameRate(readFrameRate(mSettings));
        }
        CORE_ASSERT(mFillingMode > 0);
    }

    void Game::followPage(float dt)
    {
        const int page = (int)platform::getWindowMode();
        const bool isSame = !mSettings.has(setting::WINDOW_MODE) || mSettings.getChoice(setting::WINDOW_MODE) == page;
        mPageDiffers = isSame ? 0.0f : mPageDiffers + dt;
        CORE_ASSERT(mPageDiffers >= 0.0f);
        if (mPageDiffers > PAGE_SECONDS)
        {
            mUsedWindowMode = page;
            mSettings.setChoice(setting::WINDOW_MODE, page);
        }
    }

    void Game::applyQuality()
    {
        const int level = mSettings.getChoice(setting::QUALITY);
        const bool isNewLevel = level != mUsedLevel;
        const Upscaler upscaler = readUpscaler(mSettings, mConfig.quality.upscaler);
        if (!isNewLevel && mSettings.getNumber(setting::RESOLUTION) == mUsedResolution && upscaler == mUsedUpscaler)
        {
            return;
        }
        CORE_ASSERT(level >= (int)QualityLevel::LOW && level <= (int)QualityLevel::HIGH);
        Quality quality = mConfig.quality;
        const Upscaler before = quality.upscaler;
        if (isNewLevel)
        {
            // The level doesn't decide these
            quality = makeQuality((QualityLevel)level);
            quality.autoResolution = mConfig.quality.autoResolution;
            quality.foveation = mConfig.quality.foveation;
            quality.sharpening = mConfig.quality.sharpening;
            quality.rays = mConfig.quality.rays;
            quality.rayReconstruction = mConfig.quality.rayReconstruction;
            quality.eyeRays = mConfig.quality.eyeRays;
            mSettings.setUsual(setting::RESOLUTION, quality.resolution);
        }
        mUsedLevel = level;
        mUsedResolution = mSettings.getNumber(setting::RESOLUTION);
        quality.resolution = mUsedResolution;
        quality.upscaler = upscaler == mUsedUpscaler ? before : upscaler;
        mUsedUpscaler = upscaler;
        useQuality(quality);
        CORE_ASSERT(mConfig.quality.level == (QualityLevel)level);
    }

    void Game::setQuality(const Quality& quality)
    {
        useQuality(quality);
        mSettings.setUsual(setting::QUALITY, (float)quality.level);
        mSettings.setUsual(setting::RESOLUTION, quality.resolution);
        if (const Settings::Setting* pUpscaler = mSettings.find(setting::UPSCALER))
        {
            mSettings.setUsual(setting::UPSCALER, (float)findOption(pUpscaler->options, quality.upscaler));
        }
        // It's the game's own doing, so nothing the player chose before goes over it
        mUsedLevel = mSettings.getChoice(setting::QUALITY);
        mUsedResolution = mSettings.getNumber(setting::RESOLUTION);
        mUsedUpscaler = readUpscaler(mSettings, quality.upscaler);
        CORE_ASSERT(mConfig.quality.level == quality.level);
    }

    void Game::useFrameRate(int perSecond)
    {
        CORE_ASSERT(perSecond >= 0);
        if (perSecond == mConfig.targetFps)
        {
            return;
        }
        mConfig.targetFps = perSecond;
        if (mIsHeadsetPacing)
        {
            return; // setPace() sees to it afterwards
        }
        SetTargetFPS(perSecond);
        if (perSecond > 0)
        {
            ClearWindowState(FLAG_VSYNC_HINT);
        }
        else
        {
            SetWindowState(FLAG_VSYNC_HINT);
        }
        CORE_ASSERT(mConfig.targetFps == perSecond);
    }
}
