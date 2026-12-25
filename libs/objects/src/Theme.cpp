#include "objects/Theme.h"

#include <core/Assert.h>
#include <engine/Tools.h>

#include "objects/Language.h"
#include "objects/World.h"

namespace objects
{
    void Theme::visit(Properties& values)
    {
        CORE_ASSERT(base <= ui::Base::PAPER);
        values("file", file, { .help = "In the config folder, such as theme.yaml, or empty for only the base" });
        values("base", base, { .help = "What there is before a file changes any of it, unless that says so itself", .choices = { "glass", "flat", "arcade", "paper" } });
        values("still", isStill, { .help = "Without any animations" });
    }

    ui::Theme& Theme::getKit()
    {
        if (!mIsRead)
        {
            mKit.startFrom(base);
            mIsRead = engine::isWindowOpen(); // Fonts and pictures can't be loaded without one
            const bool isFound = mIsRead && !file.empty() && mKit.open(file);
            if (mIsRead && !isFound)
            {
                mKit.loadFiles();
            }
            if (mIsRead && !isFound && !file.empty())
            {
                engine::logWarning("OBJECTS: there's no %s in the config folder for the theme on %s", file.c_str(), getName().c_str());
            }
        }
        mKit.reloadIfEdited();
        mKit.setStill(isStill || !getWorld().isPlaying());
        Language* pLanguage = getWorld().findComponent<Language>();
        const engine::Translations* pWords = pLanguage != nullptr ? &pLanguage->getWords() : nullptr;
        if (pWords != mpWords)
        {
            mpWords = pWords;
            mKit.setTranslations(pWords);
        }
        CORE_ASSERT(mKit.getVersion() > 0);
        CORE_ASSERT(mpWords == pWords);
        return mKit;
    }
}
