#pragma once

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>
#include <core/Result.h>

namespace editor
{
    // The text of a settings file, such as config/game.yaml. Changing a value leaves the rest of the file as it was written,
    // comments and all. Lists, and text over several lines, are left for a text editor.
    class SettingsFile
    {
    public:
        struct Entry
        {
            std::string key; // With its sections, such as "window.width"
            std::string text; // Without quotes
            std::string help{}; // The comment after it
            bool isQuoted = false; // So it's text, whatever it looks like
            bool isInline = false; // One of several between curly brackets
            std::size_t start = 0; // Where its value is, quotes and all
            std::size_t length = 0;
        };

        void read(std::string text);
        const std::string& getText() const { return mText; }
        const std::vector<Entry>& getAll() const { return mEntries; }
        // Null when it doesn't have it
        const Entry* find(std::string_view key) const;

        using Outcome = core::Result<bool>;
        // A flag, a number or text. One that isn't there goes at the end of its section, with that comment.
        Outcome set(const std::string& key, const core::Data& value, const std::string& help = {});
        // Takes its line out
        Outcome remove(const std::string& key);

        // As whatever it looks like
        static core::Data readValue(const Entry& entry);

    private:
        struct Section
        {
            std::string key;
            std::size_t indent = 0;
            std::size_t inside = 0; // How far what's in it is indented, or 0 before that's known
            std::size_t end = 0; // After its last line
        };

        void readLine(std::size_t start, std::size_t end, std::vector<std::size_t>& open);
        void readValueAt(const std::string& key, std::size_t start, std::size_t end);
        void readInline(const std::string& key, std::size_t start, std::size_t end);
        void addEntry(const std::string& key, std::size_t start, std::size_t end, bool isInline);

        std::string mText;
        std::vector<Entry> mEntries;
        std::vector<Section> mSections;
        std::size_t mSkipped = 0; // Lines further in than this belong to something that isn't read, while there is one
        bool mIsSkipping = false;
    };
}
