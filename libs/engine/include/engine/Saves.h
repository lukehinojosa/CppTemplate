#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <string>

#include <core/Data.h>
#include <core/DataVisitor.h>
#include <core/Result.h>

namespace engine
{
    enum class SaveState
    {
        EMPTY,
        GOOD,
        RECOVERED, // The file was damaged or gone, so this is the save before it
        NEWER, // From a later version of the game, which this one can't read and won't write over
        BROKEN
    };

    // What a menu shows of a save
    struct SaveInfo
    {
        SaveState state = SaveState::EMPTY;
        int version = 0; // That it was saved with
        std::string title; // Such as the name of the level
        double secondsPlayed = 0.0;
        std::int64_t savedAt = 0; // Seconds since the start of 1970

        // It can be loaded
        [[nodiscard]] bool isUsable() const { return state == SaveState::GOOD || state == SaveState::RECOVERED; }
    };

    // A game's progress in numbered slots, each a file next to the game, or in the browser's storage. A thing that's saved
    // lists its values in a visit(), as in core/DataVisitor.h. Values added later keep their defaults in older saves, so
    // most updates need nothing more. For the rest, raise the version and say how to change what was saved before.
    class Saves
    {
    public:
        // The name is for telling apart different kinds, such as "save" and "settings"
        explicit Saves(int version, std::string name = "save");

        // Changes a save from this version into the next one, such as by renaming a value. Older ones go through each in turn.
        void addUpgrade(int fromVersion, std::function<void(core::Data&)> upgrade);

        // False when it couldn't be written, or the slot has a newer version's save in it
        [[nodiscard]] bool save(int slot, const core::Data& data, const std::string& title = {}, double secondsPlayed = 0.0);
        core::Result<core::Data> load(int slot) const;

        template<typename T> [[nodiscard]] bool save(int slot, const T& thing, const std::string& title = {}, double secondsPlayed = 0.0)
        {
            return save(slot, core::toData(thing), title, secondsPlayed);
        }

        // Leaves the thing alone when there's nothing to load
        template<typename T> [[nodiscard]] bool load(int slot, T& thing) const
        {
            const core::Result<core::Data> data = load(slot);
            if (data.isOk())
            {
                core::fromData(data.getValue(), thing);
            }
            return data.isOk();
        }

        // Reads the file, so ask when a menu opens rather than every frame
        SaveInfo getInfo(int slot) const;
        // -1 when they're all empty
        int findLatest(int slots) const;
        void remove(int slot);
        [[nodiscard]] bool copy(int from, int to);

        int getVersion() const { return mVersion; }

    private:
        struct Opened
        {
            SaveInfo info;
            core::Data data;
        };

        Opened open(int slot) const;
        Opened openFile(const std::string& name) const;
        std::string getFile(int slot) const;
        std::string getOldFile(int slot) const; // The save before

        int mVersion = 1;
        std::string mName;
        std::map<int, std::function<void(core::Data&)>> mUpgrades;
    };

    // For menus, in the player's own time: "2026-12-16 14:05"
    std::string writeDate(std::int64_t secondsSince1970);
    // "2:05:09", or "5:09" when it's under an hour
    std::string writeDuration(double seconds);
}
