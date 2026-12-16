#pragma once

#include <string>
#include <vector>

namespace core
{
    // Read-only YAML settings. Missing files, keys, or bad values fall back to the defaults you pass,
    // so the program always runs and a partial file only overrides what it mentions.
    // Built without TEMPLATE_YAML_CONFIG, no file ever loads and everything is its default.
    class Config
    {
    public:
        // Checks $envVar first, then config/<fileName> in the working directory and a few parents
        static std::string findFile(const std::string& fileName, const char* envVar = nullptr);

        // Returns false (and keeps every value at its default) if the file can't be read
        [[nodiscard]] bool load(const std::string& path);

        // key is dotted: "physics.fixed_hz". T is bool, int, unsigned int, float, double or std::string.
        template<class T>
        [[nodiscard]] T get(const std::string& key, const T& fallback) const;

        // The names directly under a section, such as every sound listed under "sounds"; empty if it isn't there
        [[nodiscard]] std::vector<std::string> getKeys(const std::string& section) const;

        struct Setting
        {
            std::string key; // From the section on
            std::string text;
        };
        // Everything under a section that has a value, however deep
        [[nodiscard]] std::vector<Setting> getAll(const std::string& section) const;

        [[nodiscard]] bool isLoaded() const { return !mLoadedPath.empty(); }
        const std::string& getLoadedPath() const { return mLoadedPath; }

    private:
        // Everything in the file, sections included, in file order under its full dotted name
        struct Entry
        {
            std::string key;
            std::string text;
            bool hasValue = false; // False for a section
        };

        // Fills mEntries, or returns false with the reason in error
        [[nodiscard]] bool readFile(const std::string& path, std::string& error);
        // The text of a value, or nullptr if the file doesn't have one there
        [[nodiscard]] const std::string* find(const std::string& key) const;

        std::vector<Entry> mEntries;
        std::string mLoadedPath;
    };
}
