#pragma once

#include <initializer_list>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "WatchedFiles.h"

namespace core
{
    class Config;
}

namespace engine
{
    // Every word the game shows, in each language it has, from config/languages/en.yaml and others like it. Give it to
    // the theme, and menus show the word called "menu.play" wherever their text is "@menu.play".
    class Translations
    {
    public:
        // Something to write in place of its {name}
        struct Blank
        {
            std::string_view name;
            std::string value;
        };

        // Named by their usual short codes, such as "en", "pt-BR" or "ja". The first is used for words the others don't
        // have. False when that one couldn't be read; the others are left out if they can't.
        [[nodiscard]] bool open(const std::vector<std::string>& codes, const std::string& folder = "languages");
        // Adds one, or replaces it, from settings read some other way
        void add(const std::string& code, const core::Config& settings);
        // Reads every file again, for when they've been edited
        void reload();
        // That, only when one has been. Quick enough for every frame.
        void reloadIfEdited();

        // False when the game doesn't have it, nor one like it, as "de" is for "de-AT"
        [[nodiscard]] bool choose(const std::string& code);
        // The first that the player's computer or browser prefers and the game has
        void chooseSystemLanguage();

        [[nodiscard]] bool isEmpty() const { return mLanguages.empty(); }
        // The chosen one's code
        const std::string& getLanguage() const;
        // For a menu to choose from: each by its own name, and which of them is in use
        std::vector<std::string> getNames() const;
        int getChoice() const { return mChoice; }
        void choose(int choice);

        // The word or sentence, or its own key if there isn't one, so it's easy to see what's missing
        std::string get(std::string_view key) const;
        // With its blanks filled in, as in fill("hello", { { "name", player.name } })
        std::string fill(std::string_view key, std::initializer_list<Blank> blanks) const;
        // In the form the language uses for that many, with {count} filled in as well
        std::string count(std::string_view key, long long number, std::initializer_list<Blank> blanks = {}) const;
        // Null when there isn't one. It lasts until the files are read again.
        const std::string* find(std::string_view key) const;

        // Such as 12,345.6 in English and 12.345,6 in German
        std::string formatNumber(double number, int decimals = 0) const;

        // For loading fonts: every letter that's needed besides the usual European ones, and the file the language
        // asks for, if it does
        const std::string& getLetters() const { return mLetters; }
        const std::string& getFont() const;
        const std::string& getTitleFont() const;

        // Goes up with every change
        int getVersion() const { return mVersion; }

    private:
        struct Language
        {
            std::string code;
            std::string name;
            std::string font;
            std::string titleFont;
            std::string decimalPoint = ".";
            std::string thousands = ",";
            std::map<std::string, std::string, std::less<>> words;
        };

        [[nodiscard]] bool read(const std::string& code);
        int findLanguage(const std::string& code) const; // -1 when it isn't there
        const std::string* findForm(std::string_view key, long long number) const;
        static const std::string* findForm(const Language& language, std::string_view key, long long number);
        void collectLetters();
        void reportMissing() const;

        std::vector<Language> mLanguages;
        std::vector<std::string> mCodes; // Opened last
        std::string mFolder;
        std::string mLetters;
        WatchedFiles mFiles;
        int mChoice = 0;
        int mVersion = 0;
    };

    // What the player's computer, phone or browser is set to, with the one they like most first
    std::vector<std::string> getSystemLanguages();
}
