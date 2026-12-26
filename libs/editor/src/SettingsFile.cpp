#include "editor/SettingsFile.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <utility>

#include <core/Assert.h>

namespace editor
{
    namespace
    {
        constexpr std::string_view BLANKS = " \t\r";
        constexpr double MOST_WHOLE = 1e15;

        // The end of what starts with a quote, or of anything else, up to one of some letters that isn't in quotes or brackets
        std::size_t findEnd(std::string_view text, std::size_t start, std::string_view enders)
        {
            CORE_ASSERT(start <= text.size());
            char quote = 0;
            int depth = 0;
            for (std::size_t i = start; i < text.size(); i++)
            {
                const char letter = text[i];
                if (quote != 0)
                {
                    i += letter == '\\' && quote == '"' ? 1 : 0;
                    quote = letter == quote ? (char)0 : quote;
                }
                else if (depth == 0 && enders.find(letter) != std::string_view::npos)
                {
                    return i;
                }
                else if ((letter == '"' || letter == '\'') && (i == start || std::string_view(" ,{[:").find(text[i - 1]) != std::string_view::npos))
                {
                    quote = letter;
                }
                else
                {
                    depth += letter == '{' || letter == '[' ? 1 : letter == '}' || letter == ']' ? -1 : 0;
                }
            }
            CORE_ASSERT(quote == 0 || !text.empty());
            return text.size();
        }

        // Where a comment starts, which needs a space before it, or the end
        std::size_t findComment(std::string_view text, std::size_t start)
        {
            std::size_t at = findEnd(text, start, "#");
            // Bounded: by the length of the line
            while (at < text.size() && at > 0 && BLANKS.find(text[at - 1]) == std::string_view::npos)
            {
                at = at + 1 < text.size() ? text.find('#', at + 1) : text.size();
                at = std::min(at, text.size());
            }
            CORE_ASSERT(at <= text.size());
            return at;
        }

        void trim(std::string_view text, std::size_t& start, std::size_t& end)
        {
            CORE_ASSERT(end <= text.size());
            start = std::min(text.find_first_not_of(BLANKS, start), end);
            const std::size_t last = end > start ? text.find_last_not_of(BLANKS, end - 1) : std::string_view::npos;
            end = last != std::string_view::npos && last >= start ? last + 1 : start;
            CORE_ASSERT(start <= end);
        }

        std::string unquote(std::string_view text)
        {
            const bool isQuoted = text.size() >= 2 && (text.front() == '"' || text.front() == '\'') && text.back() == text.front();
            if (!isQuoted)
            {
                return std::string(text);
            }
            std::string plain;
            for (std::size_t i = 1; i + 1 < text.size(); i++)
            {
                const bool isEscape = text.front() == '"' ? text[i] == '\\' : text[i] == '\'' && text[i + 1] == '\'';
                i += isEscape && i + 2 < text.size() ? 1 : 0;
                plain += text[i];
            }
            CORE_ASSERT(plain.size() < text.size());
            return plain;
        }

        [[nodiscard]] bool readNumber(std::string_view text, double& number)
        {
            const std::from_chars_result read = std::from_chars(text.data(), text.data() + text.size(), number);
            CORE_ASSERT(text.data() != nullptr);
            return !text.empty() && read.ec == std::errc() && read.ptr == text.data() + text.size();
        }

        [[nodiscard]] bool isPlain(const std::string& text)
        {
            constexpr std::string_view TROUBLE = ":#{}[],&*!|>'\"%@`\\";
            const SettingsFile::Entry looks = { .key = "text", .text = text };
            return !text.empty() && text.find_first_of(TROUBLE) == std::string::npos && text.front() != '-' && text.front() != '?' && text.front() != ' ' && text.back() != ' '
                && text != "null" && text != "~" && SettingsFile::readValue(looks).getKind() == core::Data::Kind::TEXT;
        }

        std::string writeValue(const core::Data& value, bool isQuoted)
        {
            if (value.getKind() == core::Data::Kind::NUMBER && value.getNumber() == std::round(value.getNumber()) && std::abs(value.getNumber()) < MOST_WHOLE)
            {
                return std::to_string((std::int64_t)value.getNumber());
            }
            if (value.getKind() != core::Data::Kind::TEXT)
            {
                return value.write(false);
            }
            const std::string& text = value.getText();
            if (!isQuoted && isPlain(text))
            {
                return text;
            }
            std::string quoted = "\"";
            for (const char letter : text)
            {
                quoted += letter == '"' || letter == '\\' ? "\\" : "";
                quoted += letter == '\n' ? ' ' : letter;
            }
            CORE_ASSERT(quoted.size() > text.size());
            return quoted + "\"";
        }
    }

    core::Data SettingsFile::readValue(const Entry& entry)
    {
        CORE_ASSERT(!entry.key.empty());
        const std::string& text = entry.text;
        double number = 0.0;
        if (entry.isQuoted || text.empty())
        {
            return core::Data(text);
        }
        if (text == "true" || text == "yes" || text == "on" || text == "false" || text == "no" || text == "off")
        {
            return core::Data(text == "true" || text == "yes" || text == "on");
        }
        if (!readNumber(text, number))
        {
            return core::Data(text);
        }
        const bool isWhole = text.find_first_of(".eE") == std::string::npos && std::abs(number) < MOST_WHOLE;
        return isWhole ? core::Data((std::int64_t)number) : core::Data(number);
    }

    void SettingsFile::read(std::string text)
    {
        mText = std::move(text);
        mEntries.clear();
        mSections.clear();
        mIsSkipping = false;
        std::vector<std::size_t> open;
        std::size_t start = 0;
        // Bounded: by the length of the text
        while (start < mText.size())
        {
            const std::size_t end = std::min(mText.find('\n', start), mText.size());
            readLine(start, end, open);
            start = end + 1;
        }
        CORE_ASSERT(open.size() <= mSections.size());
        CORE_ASSERT(std::all_of(mEntries.begin(), mEntries.end(), [this](const Entry& entry) { return entry.start + entry.length <= mText.size(); }));
    }

    void SettingsFile::readLine(std::size_t start, std::size_t end, std::vector<std::size_t>& open)
    {
        CORE_ASSERT(start <= end);
        const std::string_view line(mText.data() + start, end - start);
        const std::size_t indent = line.find_first_not_of(BLANKS);
        if (indent == std::string_view::npos || line[indent] == '#')
        {
            return;
        }
        mIsSkipping = mIsSkipping && indent > mSkipped;
        // Bounded: by how many are open
        while (!open.empty() && mSections[open.back()].indent >= indent)
        {
            open.pop_back();
        }
        for (const std::size_t section : open)
        {
            mSections[section].end = std::min(end + 1, mText.size());
        }
        const std::size_t colon = findEnd(line, indent, ":");
        if (mIsSkipping || line[indent] == '-' || colon >= line.size() || (colon + 1 < line.size() && BLANKS.find(line[colon + 1]) == std::string_view::npos))
        {
            return;
        }
        const std::string name = unquote(line.substr(indent, colon - indent));
        const std::string key = open.empty() ? name : mSections[open.back()].key + "." + name;
        if (!open.empty())
        {
            mSections[open.back()].inside = indent;
        }
        std::size_t from = colon + 1;
        std::size_t to = findComment(line, from);
        trim(line, from, to);
        if (from == to)
        {
            open.push_back(mSections.size());
            mSections.push_back({ key, indent, 0, std::min(end + 1, mText.size()) });
            return;
        }
        mSkipped = indent;
        mIsSkipping = line[from] == '|' || line[from] == '>';
        if (!mIsSkipping)
        {
            readValueAt(key, start + from, start + to);
        }
    }

    void SettingsFile::readValueAt(const std::string& key, std::size_t start, std::size_t end)
    {
        CORE_ASSERT(start < end);
        CORE_ASSERT(!key.empty());
        const char first = mText[start];
        if (first == '{' && mText[end - 1] == '}')
        {
            readInline(key, start + 1, end - 1);
        }
        else if (std::string_view("{[&*!").find(first) == std::string_view::npos)
        {
            addEntry(key, start, end, false);
            const std::string_view rest(mText.data() + end, std::min(mText.find('\n', end), mText.size()) - end);
            std::size_t from = std::min(rest.find('#'), rest.size());
            std::size_t to = rest.size();
            from += from < to ? 1 : 0;
            trim(rest, from, to);
            mEntries.back().help = std::string(rest.substr(from, to - from));
        }
    }

    void SettingsFile::readInline(const std::string& key, std::size_t start, std::size_t end)
    {
        const std::string_view text(mText.data(), end);
        std::size_t at = start;
        // Bounded: by the length of the line
        while (at < end)
        {
            const std::size_t next = findEnd(text, at, ",");
            const std::size_t colon = findEnd(text, at, ":,");
            if (colon < next)
            {
                std::size_t nameEnd = colon;
                trim(text, at, nameEnd);
                std::size_t from = colon + 1;
                std::size_t to = next;
                trim(text, from, to);
                if (from < to && nameEnd > at && std::string_view("{[&*!").find(text[from]) == std::string_view::npos)
                {
                    addEntry(key + "." + unquote(text.substr(at, nameEnd - at)), from, to, true);
                }
            }
            at = next + 1;
        }
        CORE_ASSERT(at >= end);
        CORE_ASSERT(!key.empty());
    }

    void SettingsFile::addEntry(const std::string& key, std::size_t start, std::size_t end, bool isInline)
    {
        CORE_ASSERT(end > start);
        const std::string_view written(mText.data() + start, end - start);
        const bool isQuoted = written.front() == '"' || written.front() == '\'';
        mEntries.push_back({ .key = key, .text = unquote(written), .help = {}, .isQuoted = isQuoted, .isInline = isInline, .start = start, .length = end - start });
    }

    const SettingsFile::Entry* SettingsFile::find(std::string_view key) const
    {
        CORE_ASSERT(!key.empty());
        const auto it = std::find_if(mEntries.begin(), mEntries.end(), [key](const Entry& entry) { return entry.key == key; });
        return it != mEntries.end() ? &*it : nullptr;
    }

    SettingsFile::Outcome SettingsFile::set(const std::string& key, const core::Data& value, const std::string& help)
    {
        CORE_ASSERT(!key.empty());
        if (value.isGroup() || value.isList() || value.isNothing())
        {
            return Outcome::failure("a setting is a number, yes, no or text");
        }
        std::string text = mText;
        if (const Entry* pEntry = find(key))
        {
            text.replace(pEntry->start, pEntry->length, writeValue(value, pEntry->isQuoted));
            read(std::move(text));
            return true;
        }
        const std::size_t dot = key.rfind('.');
        const std::string ending = text.find("\r\n") != std::string::npos ? "\r\n" : "\n";
        const std::string line = key.substr(dot != std::string::npos ? dot + 1 : 0) + ": " + writeValue(value, false) + (help.empty() ? "" : " # " + help) + ending;
        std::string section = dot != std::string::npos ? key.substr(0, dot) : std::string();
        std::vector<std::string> titles; // Of the sections that aren't there yet, from the outermost
        const auto isIt = [&section](const Section& each) { return each.key == section; };
        auto it = std::find_if(mSections.begin(), mSections.end(), isIt);
        // Bounded: each round takes a name off
        while (it == mSections.end() && !section.empty())
        {
            const std::size_t last = section.rfind('.');
            titles.insert(titles.begin(), section.substr(last != std::string::npos ? last + 1 : 0));
            section = last != std::string::npos ? section.substr(0, last) : std::string();
            it = std::find_if(mSections.begin(), mSections.end(), isIt);
        }
        const std::size_t place = it != mSections.end() ? it->end : text.size();
        std::string added = place > 0 && text[place - 1] != '\n' ? ending : std::string();
        added += it == mSections.end() && !titles.empty() && !text.empty() ? ending : std::string();
        std::string indent(it != mSections.end() ? (it->inside > 0 ? it->inside : it->indent + 2) : 0, ' ');
        for (const std::string& title : titles)
        {
            added += indent;
            added += title;
            added += ':';
            added += ending;
            indent += "  ";
        }
        text.insert(place, added + indent + line);
        read(std::move(text));
        CORE_ASSERT(find(key) != nullptr);
        return true;
    }

    SettingsFile::Outcome SettingsFile::remove(const std::string& key)
    {
        const Entry* pEntry = find(key);
        if (pEntry == nullptr || pEntry->isInline)
        {
            return Outcome::failure(pEntry == nullptr ? "there's no setting called " + key : key + " shares its line with others, so take it out by hand");
        }
        const std::size_t before = pEntry->start > 0 ? mText.rfind('\n', pEntry->start - 1) : std::string::npos;
        const std::size_t start = before != std::string::npos ? before + 1 : 0;
        const std::size_t end = std::min(mText.find('\n', pEntry->start), mText.size() - 1) + 1;
        CORE_ASSERT(start < end);
        std::string text = mText;
        text.erase(start, end - start);
        read(std::move(text));
        CORE_ASSERT(find(key) == nullptr);
        return true;
    }
}
