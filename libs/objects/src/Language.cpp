#include "objects/Language.h"

#include <algorithm>

#include <core/Assert.h>
#include <engine/Tools.h>

#include "objects/World.h"

namespace objects
{
    void Language::visit(Properties& values)
    {
        values("codes", codes, { .help = "Such as en, de or pt-BR. The first has the words the others are missing." });
        values("folder", folder, { .help = "In the config folder, with a file such as en.yaml for each" });
        CORE_ASSERT(values.find("codes") != nullptr);
    }

    void Language::publish(NamedValues& values)
    {
        values("language", mChosen, { .help = "The code of the one that's chosen", .isSaved = true, .choices = { codes.begin(), codes.end() } });
    }

    void Language::read()
    {
        if (codes.empty() || folder.empty() || (codes == mReadCodes && folder == mReadFolder))
        {
            return;
        }
        mReadCodes = codes;
        mReadFolder = folder;
        if (!mWords.open(codes, folder))
        {
            engine::logWarning("OBJECTS: couldn't read the words for %s on %s", codes.front().c_str(), getName().c_str());
        }
        CORE_ASSERT(!mReadCodes.empty());
        CORE_ASSERT(!mReadFolder.empty());
    }

    const engine::Translations& Language::getWords()
    {
        read();
        return mWords;
    }

    void Language::onStart()
    {
        read();
        if (mWords.isEmpty())
        {
            return;
        }
        if (mChosen.empty() || !mWords.choose(mChosen))
        {
            mWords.chooseSystemLanguage();
        }
        mChosen = mWords.getLanguage();
        CORE_ASSERT(!mChosen.empty());
    }

    void Language::onUpdate(float /*dt*/)
    {
        mWords.reloadIfEdited();
    }

    void Language::onChanged()
    {
        read();
        if (!mWords.isEmpty() && !mChosen.empty() && !mWords.choose(mChosen))
        {
            mChosen = mWords.getLanguage();
        }
    }
}
