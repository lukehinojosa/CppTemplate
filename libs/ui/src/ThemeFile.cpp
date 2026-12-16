#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <string_view>

#include <core/Assert.h>
#include <core/Config.h>
#include <engine/Tools.h>

#include "BaseThemes.h"
#include "ui/Theme.h"

namespace ui
{
    namespace
    {
        constexpr std::array<const char*, 4> BASE_NAMES = { "glass", "flat", "arcade", "paper" };
        constexpr std::array<const char*, 8> ENTRANCE_NAMES = { "none", "fade", "rise", "drop", "from_left", "from_right", "pop", "spin" };
        constexpr std::array<const char*, 7> EASE_NAMES = { "linear", "in", "out", "in_out", "back", "bounce", "spring" };
        constexpr std::array<const char*, 7> IDLE_NAMES = { "none", "pulse", "bob", "sway", "spin", "blink", "sheen" };
        constexpr std::array<const char*, 3> ALIGN_NAMES = { "left", "middle", "right" };
        constexpr std::array<const char*, 4> STATE_NAMES = { "on", "hover", "pressed", "disabled" };
        constexpr std::array<Look Style::*, 4> STATES = { &Style::on, &Style::hover, &Style::pressed, &Style::disabled };

        struct ColorField
        {
            const char* pKey;
            Color Look::* pField;
        };

        struct NumberField
        {
            const char* pKey;
            float Look::* pField;
        };

        struct PairField
        {
            const char* pKey;
            Vector2 Look::* pField;
        };

        constexpr std::array<ColorField, 5> COLORS = { { { "border", &Look::border },
                                                         { "shadow", &Look::shadow },
                                                         { "text", &Look::text },
                                                         { "text_edge", &Look::textEdge },
                                                         { "text_shadow", &Look::textShadow } } };
        constexpr std::array<NumberField, 5> NUMBERS = { { { "angle", &Look::fillAngle },
                                                           { "border_width", &Look::borderWidth },
                                                           { "shadow_size", &Look::shadowSize },
                                                           { "text_edge_width", &Look::textEdgeWidth },
                                                           { "scale", &Look::scale } } };
        constexpr std::array<PairField, 3> PAIRS = { { { "shadow_shift", &Look::shadowShift },
                                                       { "text_shadow_shift", &Look::textShadowShift },
                                                       { "shift", &Look::shift } } };

        // Every key a style can have, so a misspelt one can be pointed out
        constexpr std::array<std::string_view, 36> KEYS = {
            "fill", "fill_end", "corners", "border", "shadow", "text", "text_edge", "text_shadow", "angle", "border_width", "shadow_size",
            "text_edge_width", "scale", "shadow_shift", "text_shadow_shift", "shift", "on", "hover", "pressed", "disabled", "like", "seconds",
            "enter", "leave", "idle", "image", "slice", "slice_size", "padding", "gap", "size", "text_size", "letter_gap", "upper", "align",
            "title_font"
        };

        template<std::size_t N>
        int findName(const std::array<const char*, N>& names, const std::string& text, int fallback)
        {
            for (std::size_t i = 0; i < N; i++)
            {
                if (text == names[i])
                {
                    return (int)i;
                }
            }
            if (!text.empty())
            {
                engine::logWarning("The theme says %s, which isn't one of the choices there", text.c_str());
            }
            return fallback;
        }

        std::string getText(const core::Config& settings, const std::string& key)
        {
            return settings.get<std::string>(key, "");
        }

        // Up to four numbers with commas between. Returns how many there were.
        std::size_t readNumbers(const std::string& text, std::array<float, 4>& numbers)
        {
            const char* pNext = text.c_str();
            std::size_t count = 0;
            for (float& number : numbers)
            {
                char* pEnd = nullptr;
                const float found = std::strtof(pNext, &pEnd);
                if (pEnd == pNext)
                {
                    break;
                }
                number = found;
                count++;
                pNext = *pEnd == ',' ? pEnd + 1 : pEnd;
            }
            CORE_ASSERT(count <= numbers.size());
            return count;
        }

        void readPair(const core::Config& settings, const std::string& key, Vector2& pair)
        {
            std::array<float, 4> numbers{};
            const std::size_t count = readNumbers(getText(settings, key), numbers);
            if (count > 0)
            {
                pair = { numbers[0], count > 1 ? numbers[1] : numbers[0] };
            }
        }

        void readCorners(const core::Config& settings, const std::string& key, Corners& corners)
        {
            std::array<float, 4> numbers{};
            const std::size_t count = readNumbers(getText(settings, key), numbers);
            CORE_ASSERT(count <= 4);
            for (float& number : numbers)
            {
                number = std::max(number, 0.0f);
            }
            if (count == 4)
            {
                corners = { numbers[0], numbers[1], numbers[2], numbers[3] };
            }
            else if (count > 0)
            {
                corners = roundAll(numbers[0]);
            }
        }

        // Written as just its kind, or as a section with more about it
        std::string getKind(const core::Config& settings, const std::string& key)
        {
            const std::string kind = getText(settings, key + ".kind");
            return kind.empty() ? getText(settings, key) : kind;
        }

        void readMove(const core::Config& settings, const std::string& key, Move& move)
        {
            move.kind = (Entrance)findName(ENTRANCE_NAMES, getKind(settings, key), (int)move.kind);
            move.seconds = std::max(settings.get(key + ".seconds", move.seconds), 0.0f);
            move.distance = settings.get(key + ".distance", move.distance);
            move.ease = (Ease)findName(EASE_NAMES, getText(settings, key + ".ease"), (int)move.ease);
        }

        void readLayout(const core::Config& settings, const std::string& section, Style& style)
        {
            CORE_ASSERT(!section.empty());
            style.seconds = std::max(settings.get(section + ".seconds", style.seconds), 0.0f);
            style.image = settings.get(section + ".image", style.image);
            style.slice = std::max(settings.get(section + ".slice", style.slice), 0.0f);
            style.sliceSize = std::max(settings.get(section + ".slice_size", style.sliceSize), 0.0f);
            readPair(settings, section + ".padding", style.padding);
            readPair(settings, section + ".size", style.size);
            style.gap = settings.get(section + ".gap", style.gap);
            style.text.size = std::max(settings.get(section + ".text_size", style.text.size), 1.0f);
            style.text.letterGap = settings.get(section + ".letter_gap", style.text.letterGap);
            style.text.isUpper = settings.get(section + ".upper", style.text.isUpper);
            style.text.align = (TextAlign)findName(ALIGN_NAMES, getText(settings, section + ".align"), (int)style.text.align);
            style.usesTitleFont = settings.get(section + ".title_font", style.usesTitleFont);
            readMove(settings, section + ".enter", style.enter);
            readMove(settings, section + ".leave", style.leave);
            style.idle.kind = (Idle)findName(IDLE_NAMES, getKind(settings, section + ".idle"), (int)style.idle.kind);
            style.idle.seconds = std::max(settings.get(section + ".idle.seconds", style.idle.seconds), 0.05f);
            style.idle.amount = settings.get(section + ".idle.amount", style.idle.amount);
            CORE_ASSERT(style.text.size > 0.0f);
        }

        void reportUnknownKeys(const core::Config& settings, const std::string& section)
        {
            CORE_ASSERT(!section.empty());
            for (const std::string& key : settings.getKeys(section))
            {
                if (std::find(KEYS.begin(), KEYS.end(), key) == KEYS.end())
                {
                    engine::logWarning("The theme's %s has %s, which means nothing there", section.c_str(), key.c_str());
                }
            }
        }

        [[nodiscard]] bool readHex(const std::string& text, Color& color)
        {
            CORE_ASSERT(!text.empty() && text.front() == '#');
            if (text.size() != 7 && text.size() != 9)
            {
                return false;
            }
            char* pEnd = nullptr;
            unsigned long value = std::strtoul(text.c_str() + 1, &pEnd, 16);
            if (pEnd != text.c_str() + text.size())
            {
                return false;
            }
            if (text.size() == 7)
            {
                value = value << 8 | 0xFF;
            }
            color = { (unsigned char)(value >> 24), (unsigned char)(value >> 16), (unsigned char)(value >> 8), (unsigned char)value };
            return true;
        }
    }

    bool Theme::readColor(const std::string& text, Color& color) const
    {
        CORE_ASSERT(mColors.size() < 1000);
        const std::size_t end = std::min(text.find(' '), text.size());
        const std::string name = text.substr(0, end);
        Color found = engine::WHITE;
        if (name.empty())
        {
            return false;
        }
        if (name.front() == '#')
        {
            if (!readHex(name, found))
            {
                return false;
            }
        }
        else if (name == "none")
        {
            found = engine::BLANK;
        }
        else
        {
            const auto named = std::find_if(mColors.begin(), mColors.end(), [&name](const NamedColor& each)
            {
                return each.name == name;
            });
            if (named == mColors.end())
            {
                return false;
            }
            found = named->color;
        }
        if (end < text.size())
        {
            const float percent = std::clamp(std::strtof(text.c_str() + end, nullptr), 0.0f, 100.0f);
            found.a = (unsigned char)std::lround((float)found.a * percent / 100.0f);
        }
        color = found;
        return true;
    }

    void Theme::readColors(const core::Config& settings)
    {
        for (const std::string& name : settings.getKeys("colors"))
        {
            Color color{};
            const std::string text = getText(settings, "colors." + name);
            if (!readColor(text, color))
            {
                engine::logWarning("The theme's colour %s is %s, which isn't a colour", name.c_str(), text.c_str());
                continue;
            }
            const auto known = std::find_if(mColors.begin(), mColors.end(), [&name](const NamedColor& each)
            {
                return each.name == name;
            });
            if (known != mColors.end())
            {
                known->color = color;
            }
            else
            {
                mColors.push_back({ name, color });
            }
        }
        // A game that only chooses an accent wants its buttons that colour, not fading into the base's other one
        if (!getText(settings, "colors.accent").empty() && getText(settings, "colors.second").empty())
        {
            const Color accent = getColor("accent");
            for (NamedColor& each : mColors)
            {
                each.color = each.name == "second" ? accent : each.color;
            }
        }
        CORE_ASSERT(!mColors.empty());
    }

    void Theme::readLook(const core::Config& settings, const std::string& section, Look& look) const
    {
        CORE_ASSERT(!section.empty());
        const auto read = [this, &settings, &section](const char* pKey, Color& color)
        {
            const std::string text = getText(settings, section + "." + pKey);
            if (!text.empty() && !readColor(text, color))
            {
                engine::logWarning("The theme's %s.%s is %s, which isn't a colour", section.c_str(), pKey, text.c_str());
            }
        };
        if (!getText(settings, section + ".fill").empty())
        {
            read("fill", look.fill);
            look.fillEnd = look.fill;
        }
        read("fill_end", look.fillEnd);
        for (const ColorField& field : COLORS)
        {
            read(field.pKey, look.*field.pField);
        }
        for (const NumberField& field : NUMBERS)
        {
            look.*field.pField = settings.get(section + "." + field.pKey, look.*field.pField);
        }
        for (const PairField& field : PAIRS)
        {
            readPair(settings, section + "." + field.pKey, look.*field.pField);
        }
        readCorners(settings, section + ".corners", look.corners);
        look.scale = std::max(look.scale, 0.01f);
        look.borderWidth = std::max(look.borderWidth, 0.0f);
        look.shadowSize = std::max(look.shadowSize, 0.0f);
        CORE_ASSERT(look.scale > 0.0f);
    }

    Style Theme::readStyle(const core::Config& settings, const std::string& name, const Style& start) const
    {
        const std::string section = "styles." + name;
        Style style = start;
        CORE_ASSERT(!name.empty());
        reportUnknownKeys(settings, section);
        // What's said about it without a state goes for every state
        readLook(settings, section, style.normal);
        for (Look Style::* pState : STATES)
        {
            readLook(settings, section, style.*pState);
        }
        if (!getText(settings, section + ".fill").empty())
        {
            matchFill(style);
        }
        for (std::size_t i = 0; i < STATES.size(); i++)
        {
            readLook(settings, section + "." + STATE_NAMES[i], style.*STATES[i]);
        }
        readLayout(settings, section, style);
        CORE_ASSERT(style.normal.scale > 0.0f);
        return style;
    }

    void Theme::load(const core::Config& settings, const std::string& assets)
    {
        const Base base = (Base)findName(BASE_NAMES, getText(settings, "base"), (int)Base::GLASS);
        startFrom(base);
        readColors(settings);
        mAssets = assets;
        const PartStyles parts = makeBaseStyles(base, *this);
        for (std::size_t i = 0; i < mStyles.size(); i++)
        {
            mStyles[i].style = i < parts.size() ? parts[i] : Style();
        }
        for (const std::string& name : settings.getKeys("styles"))
        {
            const auto isNamed = [&name](const NamedStyle& each)
            {
                return each.name == name;
            };
            auto known = std::find_if(mStyles.begin(), mStyles.end(), isNamed);
            if (known == mStyles.end())
            {
                mStyles.push_back({ name, {}, {} });
                known = mStyles.end() - 1;
            }
            // A style of the game's own starts as a copy of another
            const std::string like = getText(settings, "styles." + name + ".like");
            known->style = readStyle(settings, name, like.empty() ? known->style : getStyle(findStyle(like)));
        }
        mFontPath = getText(settings, "font").empty() ? "" : mAssets + "/" + getText(settings, "font");
        mTitleFontPath = getText(settings, "title_font").empty() ? "" : mAssets + "/" + getText(settings, "title_font");
        mExtraLetters = getText(settings, "extra_letters");
        mMotion = std::max(settings.get("motion", 1.0f), 0.0f);
        mStagger = std::max(settings.get("stagger", 0.04f), 0.0f);
        const ThemeSounds usual;
        mSounds.move = settings.get("sounds.move", usual.move);
        mSounds.click = settings.get("sounds.click", usual.click);
        mVersion++;
        CORE_ASSERT(mStyles.size() >= parts.size());
    }
}
