#include "ui/Theme.h"

#include <filesystem>

#include <core/Assert.h>
#include <core/Config.h>
#include <engine/Tools.h>

#include "BaseThemes.h"

namespace ui
{
    namespace
    {
        constexpr float SECONDS_BETWEEN_LOOKS = 0.5f;

        // 0 when there's no such file, as inside an Android app
        long long getFileTime(const std::string& path)
        {
            std::error_code error;
            const std::filesystem::file_time_type time = std::filesystem::last_write_time(path, error);
            return error ? 0 : (long long)time.time_since_epoch().count();
        }

        engine::Font3D loadFont(const std::string& path, const std::string& extraLetters)
        {
            engine::Font3D font;
            if (!path.empty())
            {
                font = engine::Font3D(path, extraLetters);
            }
            return font;
        }
    }

    Theme::Theme(Base base)
    {
        startFrom(base);
        CORE_ASSERT(mStyles.size() == (std::size_t)Part::COUNT);
    }

    void Theme::startFrom(Base base)
    {
        mColors = getBaseColors(base);
        CORE_ASSERT(!mColors.empty());
        const PartStyles parts = makeBaseStyles(base, *this);
        for (std::size_t i = 0; i < parts.size(); i++)
        {
            if (i >= mStyles.size())
            {
                mStyles.push_back({ getPartName((Part)i), {}, {} });
            }
            mStyles[i].style = parts[i];
        }
        mVersion++;
        CORE_ASSERT(mStyles.size() >= parts.size());
    }

    Style& Theme::addStyle(const std::string& name, Part like)
    {
        CORE_ASSERT(!name.empty());
        const Style style = getStyle(like);
        for (NamedStyle& each : mStyles)
        {
            if (each.name == name)
            {
                each.style = style;
                return each.style;
            }
        }
        mStyles.push_back({ name, style, {} });
        CORE_ASSERT(mStyles.size() > (std::size_t)Part::COUNT);
        return mStyles.back().style;
    }

    void Theme::loadFiles()
    {
        mFont = loadFont(mFontPath, mExtraLetters);
        if (!mFont.isLoaded())
        {
            mFont = engine::Font3D::makePlain(mExtraLetters);
        }
        mTitleFont = loadFont(mTitleFontPath, mExtraLetters);
        for (NamedStyle& named : mStyles)
        {
            named.image = {};
            if (named.style.image.empty())
            {
                continue;
            }
            named.image = engine::Texture(mAssets + "/" + named.style.image);
            if (named.image.isLoaded())
            {
                named.image.setSmoothing(engine::Smoothing::SMOOTH);
                named.image.setRepeating(false);
            }
            else
            {
                engine::logWarning("Couldn't load %s for the theme's %s style", named.style.image.c_str(), named.name.c_str());
            }
        }
        mVersion++;
        CORE_ASSERT(mFont.isLoaded());
    }

    bool Theme::open(const std::string& fileName, const std::string& assets)
    {
        core::Config settings;
        const std::string path = core::Config::findFile(fileName, "GAME_THEME");
        const bool isLoaded = settings.load(path);
        if (isLoaded)
        {
            load(settings, assets);
            mFileName = path;
            mFileTime = getFileTime(path);
        }
        loadFiles();
        CORE_ASSERT(mVersion > 0);
        return isLoaded;
    }

    void Theme::reloadIfEdited(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        mSinceLook += dt;
        if (mFileName.empty() || mSinceLook < SECONDS_BETWEEN_LOOKS)
        {
            return;
        }
        mSinceLook = 0.0f;
        const long long time = getFileTime(mFileName);
        if (time == 0 || time == mFileTime)
        {
            return;
        }
        mFileTime = time;
        core::Config settings;
        if (settings.load(mFileName)) // Otherwise it's half saved or has a mistake, so the old one stays
        {
            load(settings, std::string(mAssets));
            loadFiles();
        }
    }

    int Theme::findStyle(const std::string& name) const
    {
        CORE_ASSERT(!name.empty());
        for (std::size_t i = 0; i < mStyles.size(); i++)
        {
            if (mStyles[i].name == name)
            {
                return (int)i;
            }
        }
        engine::logWarning("The theme has no style called %s", name.c_str());
        return (int)Part::PLAIN;
    }

    const Style& Theme::getStyle(int number) const
    {
        const bool isThere = CORE_ASSERT(number >= 0 && (std::size_t)number < mStyles.size());
        return mStyles[isThere ? (std::size_t)number : 0].style;
    }

    Style& Theme::editStyle(int number)
    {
        const bool isThere = CORE_ASSERT(number >= 0 && (std::size_t)number < mStyles.size());
        return mStyles[isThere ? (std::size_t)number : 0].style;
    }

    const engine::Texture* Theme::getImage(int style) const
    {
        if (!CORE_ASSERT(style >= 0 && (std::size_t)style < mStyles.size()))
        {
            return nullptr;
        }
        const engine::Texture& image = mStyles[(std::size_t)style].image;
        return image.isLoaded() ? &image : nullptr;
    }

    Color Theme::getColor(const std::string& name) const
    {
        Color color = engine::WHITE;
        CORE_ASSERT(!name.empty());
        if (!readColor(name, color))
        {
            engine::logWarning("The theme has no colour called %s", name.c_str());
        }
        return color;
    }
}
