#include "engine/Saves.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <utility>

#include "core/Assert.h"
#include "engine/Storage.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        constexpr const char* CHECKSUM = "checksum ";
        constexpr std::size_t DIGITS = 8;

        // A different number for nearly any change, to notice damage
        std::uint32_t sum(std::string_view text)
        {
            std::uint32_t hash = 2166136261u;
            for (const char letter : text)
            {
                hash = (hash ^ (unsigned char)letter) * 16777619u;
            }
            return hash;
        }

        std::string seal(const std::string& json)
        {
            CORE_ASSERT(!json.empty());
            return CHECKSUM + format("%08x", (unsigned int)sum(json)) + "\n" + json;
        }

        // Takes the checksum off its top. One without any is taken as it is, so saves can be edited by hand while making
        // a game.
        [[nodiscard]] bool unseal(std::string& text)
        {
            const std::string start = CHECKSUM;
            if (text.compare(0, start.size(), start) != 0)
            {
                return true;
            }
            const std::size_t end = text.find('\n');
            if (end == std::string::npos || end < start.size() + DIGITS)
            {
                return false;
            }
            const std::uint32_t wanted = (std::uint32_t)std::strtoul(text.c_str() + start.size(), nullptr, 16);
            text.erase(0, end + 1);
            return sum(text) == wanted;
        }
    }

    Saves::Saves(int version, std::string name) : mVersion(std::max(version, 1)), mName(std::move(name))
    {
        CORE_ASSERT(version >= 1);
        CORE_ASSERT(!mName.empty());
    }

    void Saves::addUpgrade(int fromVersion, std::function<void(core::Data&)> upgrade)
    {
        if (CORE_ASSERT(fromVersion >= 1 && fromVersion < mVersion) && CORE_ASSERT(upgrade != nullptr))
        {
            mUpgrades[fromVersion] = std::move(upgrade);
        }
    }

    std::string Saves::getFile(int slot) const
    {
        CORE_ASSERT(slot >= 0);
        return format("%s_%d.json", mName.c_str(), slot);
    }

    std::string Saves::getOldFile(int slot) const
    {
        CORE_ASSERT(slot >= 0);
        return format("%s_%d.old.json", mName.c_str(), slot);
    }

    Saves::Opened Saves::openFile(const std::string& name) const
    {
        Opened opened;
        std::string text = loadText(name);
        if (text.empty())
        {
            return opened;
        }
        opened.info.state = SaveState::BROKEN;
        if (!unseal(text))
        {
            return opened;
        }
        core::Result<core::Data> whole = core::Data::read(text);
        if (!whole.isOk())
        {
            logWarning("SAVES: can't read %s: %s", name.c_str(), whole.getError().c_str());
            return opened;
        }
        const core::Data& file = whole.getValue();
        opened.info.version = (int)file.get("version").getWhole();
        opened.info.title = file.get("title").getText();
        opened.info.secondsPlayed = std::max(file.get("seconds_played").getNumber(), 0.0);
        opened.info.savedAt = file.get("saved_at").getWhole();
        if (opened.info.version >= 1 && file.has("data"))
        {
            opened.info.state = opened.info.version > mVersion ? SaveState::NEWER : SaveState::GOOD;
            opened.data = file.get("data");
        }
        CORE_ASSERT(opened.info.state != SaveState::EMPTY);
        return opened;
    }

    Saves::Opened Saves::open(int slot) const
    {
        if (!CORE_ASSERT(slot >= 0))
        {
            return {};
        }
        Opened opened = openFile(getFile(slot));
        if (opened.info.state != SaveState::EMPTY && opened.info.state != SaveState::BROKEN)
        {
            return opened;
        }
        Opened before = openFile(getOldFile(slot));
        if (before.info.state == SaveState::GOOD)
        {
            before.info.state = SaveState::RECOVERED;
        }
        const bool isBetter = before.info.state == SaveState::RECOVERED || before.info.state == SaveState::NEWER;
        return isBetter ? std::move(before) : std::move(opened);
    }

    bool Saves::save(int slot, const core::Data& data, const std::string& title, double secondsPlayed)
    {
        if (!CORE_ASSERT(slot >= 0) || !CORE_ASSERT(std::isfinite(secondsPlayed)))
        {
            return false;
        }
        if (open(slot).info.state == SaveState::NEWER)
        {
            logWarning("SAVES: slot %d has a save from a newer version of the game, so it's left alone", slot);
            return false;
        }
        // Only a good one is worth keeping in place of the one already kept
        if (openFile(getFile(slot)).info.state == SaveState::GOOD && !saveText(getOldFile(slot), loadText(getFile(slot))))
        {
            logWarning("SAVES: couldn't keep the save before in slot %d", slot);
        }
        core::Data file = core::Data::makeGroup();
        file.set("version", mVersion);
        file.set("title", title);
        file.set("seconds_played", secondsPlayed);
        file.set("saved_at", (std::int64_t)std::time(nullptr));
        file.set("data", data);
        return saveText(getFile(slot), seal(file.write()));
    }

    core::Result<core::Data> Saves::load(int slot) const
    {
        Opened opened = open(slot);
        switch (opened.info.state)
        {
        case SaveState::EMPTY:
            return core::Result<core::Data>::failure("the slot is empty");
        case SaveState::NEWER:
            return core::Result<core::Data>::failure("it's from a newer version of the game");
        case SaveState::BROKEN:
            return core::Result<core::Data>::failure("the file is damaged");
        case SaveState::RECOVERED:
            logWarning("SAVES: slot %d was damaged, so this is the save before", slot);
            break;
        case SaveState::GOOD:
            break;
        }
        CORE_ASSERT(opened.info.version >= 1 && opened.info.version <= mVersion);
        for (int version = opened.info.version; version < mVersion; version++)
        {
            const auto it = mUpgrades.find(version);
            if (it != mUpgrades.end())
            {
                it->second(opened.data);
            }
        }
        return std::move(opened.data);
    }

    SaveInfo Saves::getInfo(int slot) const
    {
        return open(slot).info;
    }

    int Saves::findLatest(int slots) const
    {
        CORE_ASSERT(slots > 0);
        int latest = -1;
        std::int64_t when = 0;
        for (int slot = 0; slot < slots; slot++)
        {
            const SaveInfo info = getInfo(slot);
            if (info.isUsable() && (latest < 0 || info.savedAt > when))
            {
                latest = slot;
                when = info.savedAt;
            }
        }
        CORE_ASSERT(latest < slots);
        return latest;
    }

    void Saves::remove(int slot)
    {
        CORE_ASSERT(slot >= 0);
        removeText(getOldFile(slot)); // First, or it'd be taken for a save to recover
        removeText(getFile(slot));
    }

    bool Saves::copy(int from, int to)
    {
        const Opened opened = open(from);
        if (!CORE_ASSERT(from != to) || !opened.info.isUsable() || getInfo(to).state == SaveState::NEWER)
        {
            return false;
        }
        const std::string text = loadText(opened.info.state == SaveState::GOOD ? getFile(from) : getOldFile(from));
        CORE_ASSERT(!text.empty());
        removeText(getOldFile(to));
        return saveText(getFile(to), text);
    }

    std::string writeDate(std::int64_t secondsSince1970)
    {
        const std::time_t when = (std::time_t)secondsSince1970;
        const std::tm* pLocal = std::localtime(&when);
        std::array<char, 32> text{};
        if (!CORE_ASSERT(pLocal != nullptr) || std::strftime(text.data(), text.size(), "%Y-%m-%d %H:%M", pLocal) == 0)
        {
            return {};
        }
        return text.data();
    }

    std::string writeDuration(double seconds)
    {
        const std::int64_t whole = std::isfinite(seconds) ? (std::int64_t)std::clamp(seconds, 0.0, 1.0e9) : 0;
        const int hours = (int)(whole / 3600);
        const int minutes = (int)(whole / 60 % 60);
        const int left = (int)(whole % 60);
        CORE_ASSERT(minutes < 60 && left < 60);
        return hours > 0 ? format("%d:%02d:%02d", hours, minutes, left) : format("%d:%02d", minutes, left);
    }
}
