#include "engine/ScreenShader.h"

#include "shaders/picture.vert.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <filesystem>
#include <optional>
#include <utility>

#include "core/Assert.h"
#include "core/Numbers.h"
#include "engine/Color.h"
#include "engine/Storage.h"
#include "engine/Tools.h"

namespace engine
{
    namespace
    {
        using Setting = ScreenShader::Setting;
        using Kind = Setting::Kind;

        constexpr std::string_view SPACES = " \t\r\n";

        std::string_view trim(std::string_view text)
        {
            const std::size_t start = std::min(text.find_first_not_of(SPACES), text.size());
            const std::size_t end = text.find_last_not_of(SPACES);
            CORE_ASSERT(end == std::string_view::npos || end >= start);
            return end != std::string_view::npos ? text.substr(start, end + 1 - start) : std::string_view();
        }

        // Up to that, moving past it. All of it when it isn't there.
        std::string_view take(std::string_view& text, std::string_view mark)
        {
            const std::size_t end = text.find(mark);
            const std::string_view found = trim(text.substr(0, end));
            CORE_ASSERT(!mark.empty());
            text = end != std::string_view::npos ? text.substr(end + mark.size()) : std::string_view();
            return found;
        }

        std::optional<int> readPart(std::string_view text)
        {
            constexpr std::string_view DIGITS = "0123456789abcdef";
            CORE_ASSERT(text.size() == 2);
            const std::size_t first = DIGITS.find(text[0]);
            const std::size_t second = DIGITS.find(text[1]);
            const bool isOne = first != std::string_view::npos && second != std::string_view::npos;
            return isOne ? std::optional((int)(first * 16 + second)) : std::nullopt;
        }

        // What a setting is without anyone changing it, such as 0.5, yes, 0.5,1 or #ffcc88. False when it isn't that.
        [[nodiscard]] bool readUsual(std::string_view text, Setting& setting)
        {
            CORE_ASSERT(!setting.name.empty());
            if (setting.kind == Kind::COLOR)
            {
                const bool isColor = text.size() == 7 && text.front() == '#';
                const std::optional<int> red = isColor ? readPart(text.substr(1, 2)) : std::nullopt;
                const std::optional<int> green = isColor ? readPart(text.substr(3, 2)) : std::nullopt;
                const std::optional<int> blue = isColor ? readPart(text.substr(5, 2)) : std::nullopt;
                setting.usual = { (float)red.value_or(255) / 255.0f, (float)green.value_or(255) / 255.0f, (float)blue.value_or(255) / 255.0f, 1.0f };
                return red.has_value() && green.has_value() && blue.has_value();
            }
            if (setting.kind == Kind::WHOLE && (text == "yes" || text == "no"))
            {
                setting.kind = Kind::FLAG;
                setting.usual.x = text == "yes" ? 1.0f : 0.0f;
                return true;
            }
            const std::optional<float> first = core::readFraction(take(text, ","));
            const std::optional<float> second = core::readFraction(trim(text));
            setting.usual = { first.value_or(0.0f), second.value_or(0.0f), 0.0f, 0.0f };
            CORE_ASSERT(setting.kind != Kind::COLOR);
            return first.has_value() && (setting.kind != Kind::PLACE || second.has_value());
        }

        // The part after a value, such as "0.01 from 0 to 0.1: How far it sways", or only what it's for
        void readNote(std::string_view note, Setting& setting)
        {
            const std::string_view all = trim(note);
            std::string_view limits = take(note, ":");
            const std::string_view usual = take(limits, " from ");
            CORE_ASSERT(setting.least == setting.most);
            if (!readUsual(usual, setting))
            {
                setting.help = all;
                return;
            }
            setting.help = trim(note);
            const std::optional<float> least = core::readFraction(take(limits, " to "));
            const std::optional<float> most = core::readFraction(trim(limits));
            if (least.has_value() && most.has_value() && *most > *least)
            {
                setting.least = *least;
                setting.most = *most;
            }
            CORE_ASSERT(setting.most >= setting.least);
        }

        std::optional<Setting> readLine(std::string_view line)
        {
            constexpr std::array<std::pair<std::string_view, Kind>, 4> KINDS = { { { "float ", Kind::NUMBER }, { "int ", Kind::WHOLE }, { "float2 ", Kind::PLACE }, { "float3 ", Kind::COLOR } } };
            const auto it = std::find_if(KINDS.begin(), KINDS.end(), [line](const std::pair<std::string_view, Kind>& kind) { return line.starts_with(kind.first); });
            if (it == KINDS.end())
            {
                return std::nullopt;
            }
            line.remove_prefix(it->first.size());
            Setting setting;
            setting.name = take(line, ";");
            setting.kind = it->second;
            const std::size_t note = line.find("//");
            if (setting.name.empty() || setting.name.find_first_of(" []") != std::string::npos)
            {
                return std::nullopt; // A list, which has no place in the Inspector
            }
            CORE_ASSERT(setting.kind != Kind::FLAG);
            readNote(note != std::string_view::npos ? line.substr(note + 2) : std::string_view(), setting);
            return setting;
        }

        [[nodiscard]] bool isCompiled()
        {
            return std::string_view(shaders::PICTURE_VERT).find("gpu-shader ") != std::string_view::npos;
        }
    }

    ScreenShader::Settings ScreenShader::readSettings(std::string_view text)
    {
        Settings settings;
        const std::size_t start = text.find("cbuffer ");
        const std::size_t opens = start != std::string_view::npos ? text.find('{', start) : std::string_view::npos;
        const std::size_t end = opens != std::string_view::npos ? text.find("\n}", opens) : std::string_view::npos;
        if (end == std::string_view::npos)
        {
            return settings;
        }
        CORE_ASSERT(end > opens);
        std::string_view values = text.substr(opens + 1, end - opens - 1);
        // Bounded: each time takes another line
        while (!values.empty())
        {
            const std::optional<Setting> setting = readLine(take(values, "\n"));
            if (setting.has_value())
            {
                settings.push_back(*setting);
            }
        }
        CORE_ASSERT(settings.size() <= text.size());
        return settings;
    }

    bool ScreenShader::usesTime(std::string_view text)
    {
        constexpr std::string_view WORD = "time";
        const auto isLetter = [](char letter) { return std::isalnum((unsigned char)letter) != 0 || letter == '_'; };
        CORE_ASSERT(!isLetter(' '));
        // Bounded: each time takes another line
        while (!text.empty())
        {
            const std::string_view line = take(text, "\n");
            const std::string_view code = line.substr(0, line.find("//"));
            for (std::size_t at = code.find(WORD); at != std::string_view::npos; at = code.find(WORD, at + 1))
            {
                const std::size_t end = at + WORD.size();
                if ((at == 0 || !isLetter(code[at - 1])) && (end == code.size() || !isLetter(code[end])))
                {
                    return true;
                }
            }
        }
        return false;
    }

    std::vector<std::string> ScreenShader::listMade(const std::string& path)
    {
        CORE_ASSERT(isOne(path));
        const std::filesystem::path file(path);
        const std::string made = (file.parent_path() / "generated" / file.stem()).generic_string();
        CORE_ASSERT(made.ends_with(".frag"));
        return { made, made + ".gpu" };
    }

    void ScreenShader::read()
    {
        mShader = {};
        mIsTried = false;
        mIsMoving = false;
        mProblem.clear();
        mpSettings = std::make_shared<const Settings>();
        mWatched.clear();
        if (mPath.empty())
        {
            return;
        }
        if (!isOne(mPath))
        {
            mProblem = mPath + " has to end in " + ENDING;
            return;
        }
        mWatched.add(mPath);
        for (const std::string& made : listMade(mPath))
        {
            mWatched.add(made);
        }
        const std::string text = readText(mPath);
        mProblem = text.empty() ? "there's no " + mPath : std::string();
        mpSettings = std::make_shared<const Settings>(readSettings(text));
        mIsMoving = usesTime(text);
        CORE_ASSERT(mpSettings != nullptr);
    }

    bool ScreenShader::follow(const std::string& path)
    {
        if (path == mPath && !mWatched.haveChanged())
        {
            return false;
        }
        mPath = path;
        read();
        CORE_ASSERT(mPath == path);
        return true;
    }

    Shader* ScreenShader::getShader()
    {
        if (!mIsTried && !mPath.empty() && mProblem.empty())
        {
            mIsTried = true;
            const std::vector<std::string> made = listMade(mPath);
            const std::string text = readText(isCompiled() ? made.back() : made.front());
            CORE_ASSERT(isWindowOpen());
            if (!text.empty())
            {
                mShader = Shader(shaders::PICTURE_VERT, text.c_str());
            }
            if (!mShader.isLoaded())
            {
                mProblem = text.empty() ? mPath + " hasn't been converted yet, which python tools/build_shaders.py does" : "the graphics driver found a mistake in " + mPath;
                logWarning("SCREEN EFFECTS: %s", mProblem.c_str());
            }
        }
        CORE_ASSERT(!mShader.isLoaded() || !mPath.empty());
        return mShader.isLoaded() ? &mShader : nullptr;
    }
}
