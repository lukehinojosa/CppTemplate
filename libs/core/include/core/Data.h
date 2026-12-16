#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "Result.h"

namespace core
{
    // Values inside one another, such as a save or a map: groups of named values, lists, text, numbers and flags. It
    // reads and writes JSON. Asking for something that isn't there gives a fallback, so a file can't crash the game.
    // NOLINTNEXTLINE(misc-no-recursion): copying one copies those inside it, which are never deep
    class Data
    {
    public:
        enum class Kind
        {
            NOTHING,
            FLAG,
            WHOLE, // A whole number
            NUMBER,
            TEXT,
            LIST,
            GROUP
        };

        Data() = default;
        Data(bool isOn) : mKind(Kind::FLAG), mWhole(isOn ? 1 : 0) {}
        Data(int whole) : mKind(Kind::WHOLE), mWhole(whole) {}
        Data(std::int64_t whole) : mKind(Kind::WHOLE), mWhole(whole) {}
        Data(float number) : Data((double)number) {}
        Data(double number);
        Data(const char* pText) : mKind(Kind::TEXT), mText(pText) {}
        Data(std::string text) : mKind(Kind::TEXT), mText(std::move(text)) {}

        static Data makeList();
        static Data makeGroup();

        Kind getKind() const { return mKind; }
        [[nodiscard]] bool isNothing() const { return mKind == Kind::NOTHING; }
        [[nodiscard]] bool isList() const { return mKind == Kind::LIST; }
        [[nodiscard]] bool isGroup() const { return mKind == Kind::GROUP; }

        // As what it is, or the fallback when it's something else. Numbers of either kind read as the other.
        [[nodiscard]] bool getFlag(bool fallback = false) const { return mKind == Kind::FLAG ? mWhole != 0 : fallback; }
        std::int64_t getWhole(std::int64_t fallback = 0) const;
        double getNumber(double fallback = 0.0) const;
        std::string getText(const std::string& fallback = {}) const { return mKind == Kind::TEXT ? mText : fallback; }

        // How many are in a list or group
        std::size_t getCount() const { return mItems.size(); }
        // One of those, in order, or an empty one past the end
        const Data& at(std::size_t index) const;
        const std::string& getName(std::size_t index) const; // Only a group's have names

        // From a group, or an empty one when it isn't there
        const Data& get(std::string_view name) const;
        [[nodiscard]] bool has(std::string_view name) const { return find(name) < mNames.size(); }
        // Adds it when it isn't there. This becomes a group if it was anything else.
        Data& operator[](std::string_view name);
        void set(std::string_view name, Data value) { (*this)[name] = std::move(value); }
        void remove(std::string_view name);
        // Keeps its value. Nothing happens when it isn't there.
        void rename(std::string_view from, const std::string& to);
        // To the end of a list, which this becomes if it was anything else
        Data& add(Data value);

        // As JSON, over several lines or all on one
        std::string write(bool isSpread = true) const;
        static Result<Data> read(std::string_view json);

        static constexpr std::size_t DEEPEST = 64; // Values inside values; more isn't read

    private:
        class Reader;
        class Writer;

        std::size_t find(std::string_view name) const;

        Kind mKind = Kind::NOTHING;
        std::int64_t mWhole = 0;
        double mNumber = 0.0;
        std::string mText;
        std::vector<std::string> mNames; // Of a group's, in the same order
        std::vector<Data> mItems;
    };
}
