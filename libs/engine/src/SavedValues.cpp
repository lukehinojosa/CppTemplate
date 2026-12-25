#include "engine/SavedValues.h"

#include <core/Assert.h>

#include "engine/Storage.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        constexpr int SLOT = 0;
        constexpr float SECONDS_TO_SAVE = 0.5f; // After the last change
        constexpr float MOST_SECONDS = 10.0f; // For what never stops changing, such as the time played
    }

    void SavedValues::open(const std::string& title)
    {
        mFile.reset();
        mValues = core::Data::makeGroup();
        mIsUnsaved = false;
        if (title.empty())
        {
            return;
        }
        mFile.emplace(1, makeFileName(title) + "_values");
        if (mFile->getInfo(SLOT).state == SaveState::EMPTY)
        {
            return;
        }
        const core::Result<core::Data> read = mFile->load(SLOT);
        if (read.isOk() && read.getValue().isGroup())
        {
            mValues = read.getValue();
        }
        else
        {
            logWarning("SAVES: what %s saved can't be read, so it starts without any", title.c_str());
        }
        CORE_ASSERT(mValues.isGroup());
    }

    void SavedValues::noteChange()
    {
        CORE_ASSERT(mValues.isGroup());
        mSinceUnsaved = mIsUnsaved ? mSinceUnsaved : 0.0f;
        mSinceChange = 0.0f;
        mIsUnsaved = true;
    }

    void SavedValues::set(std::string_view name, const core::Data& value)
    {
        if (!CORE_ASSERT(!name.empty()) || (mValues.has(name) && mValues.get(name).write(false) == value.write(false)))
        {
            return;
        }
        mValues.set(name, value);
        noteChange();
    }

    void SavedValues::remove(std::string_view name)
    {
        if (mValues.has(name))
        {
            mValues.remove(name);
            noteChange();
        }
        CORE_ASSERT(!mValues.has(name));
    }

    void SavedValues::clear()
    {
        if (mValues.getCount() > 0)
        {
            mValues = core::Data::makeGroup();
            noteChange();
        }
        CORE_ASSERT(mValues.getCount() == 0);
    }

    void SavedValues::update(float dt)
    {
        CORE_ASSERT(dt >= 0.0f);
        if (!mIsUnsaved)
        {
            return;
        }
        mSinceChange += dt;
        mSinceUnsaved += dt;
        if ((mSinceChange >= SECONDS_TO_SAVE || mSinceUnsaved >= MOST_SECONDS) && !save())
        {
            logWarning("SAVES: couldn't save the game's values, so what changed is lost when it ends");
        }
        CORE_ASSERT(mSinceChange <= mSinceUnsaved);
    }

    bool SavedValues::save()
    {
        const bool isNeeded = mIsUnsaved && mFile.has_value();
        mIsUnsaved = false;
        return !isNeeded || mFile->save(SLOT, mValues);
    }
}
