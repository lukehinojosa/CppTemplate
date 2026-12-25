#include "ui/Theme.h"

#include <core/Assert.h>
#include <core/Config.h>
#include <engine/Tools.h>
#include <engine/Translations.h>

#include "BaseThemes.h"

namespace ui
{
    namespace
    {
        // Along with the letters, for styles shown in capitals
        std::string addCapitals(const std::string& letters)
        {
            std::string all = letters;
            const char* pNext = letters.c_str();
            int letter = readLetter(pNext);
            // Bounded: each letter is read once, up to the end of the text
            while (letter != 0)
            {
                const int capital = toUpper(letter);
                if (capital != letter)
                {
                    appendLetter(all, capital);
                }
                letter = readLetter(pNext);
            }
            CORE_ASSERT(all.size() >= letters.size());
            return all;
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

    void Theme::loadFonts()
    {
        std::string path = mFontPath;
        std::string titlePath = mTitleFontPath;
        std::string letters = mExtraLetters;
        if (mpTranslations != nullptr)
        {
            // The theme's own fonts seldom have the letters of a language that asks for another
            const std::string& font = mpTranslations->getFont();
            const std::string& title = mpTranslations->getTitleFont();
            path = font.empty() ? path : mAssets + "/" + font;
            titlePath = !title.empty() ? mAssets + "/" + title : font.empty() ? titlePath : "";
            letters += addCapitals(mpTranslations->getLetters());
        }
        CORE_ASSERT(letters.size() >= mExtraLetters.size());
        CORE_ASSERT(!mAssets.empty());
        const std::string wanted = path + "\n" + titlePath + "\n" + letters;
        CORE_ASSERT(wanted.size() >= 2);
        if (wanted == mLoadedFonts)
        {
            return;
        }
        mLoadedFonts = wanted;
        mFont = loadFont(path, letters);
        if (!mFont.isLoaded())
        {
            mFont = engine::Font3D::makePlain(letters);
        }
        mTitleFont = loadFont(titlePath, letters);
        mVersion++;
        CORE_ASSERT(mFont.isLoaded());
    }

    void Theme::setTranslations(const engine::Translations* pTranslations)
    {
        mpTranslations = pTranslations;
        mWordsVersion = -1;
        matchLanguage();
        CORE_ASSERT(mVersion > 0);
    }

    const char* Theme::translate(const std::string& text) const
    {
        if (mpTranslations == nullptr || text.size() < 2 || text.front() != '@')
        {
            return text.c_str();
        }
        const std::string* pWords = mpTranslations->find(std::string_view(text).substr(1));
        return pWords != nullptr ? pWords->c_str() : text.c_str();
    }

    void Theme::matchLanguage()
    {
        const int version = mpTranslations != nullptr ? mpTranslations->getVersion() : 0;
        if (version == mWordsVersion)
        {
            return;
        }
        mWordsVersion = version;
        if (mFont.isLoaded()) // Otherwise loadFiles() is yet to come
        {
            loadFonts();
        }
        mVersion++;
        CORE_ASSERT(mWordsVersion >= 0);
    }

    void Theme::loadFiles()
    {
        mLoadedFonts.clear();
        loadFonts();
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
        }
        loadFiles();
        mFiles.clear();
        for (const std::string* pFile : { &mFileName, &mFontPath, &mTitleFontPath })
        {
            if (!pFile->empty())
            {
                mFiles.add(*pFile);
            }
        }
        CORE_ASSERT(mVersion > 0);
        return isLoaded;
    }

    void Theme::reloadIfEdited()
    {
        if (!mFiles.haveChanged())
        {
            return;
        }
        CORE_ASSERT(!mFileName.empty());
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

    std::vector<std::string_view> Theme::getStyleNames() const
    {
        std::vector<std::string_view> names;
        names.reserve(mStyles.size());
        for (const NamedStyle& each : mStyles)
        {
            names.emplace_back(each.name);
        }
        CORE_ASSERT(names.size() >= (std::size_t)Part::COUNT);
        return names;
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
