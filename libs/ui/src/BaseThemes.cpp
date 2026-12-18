#include "BaseThemes.h"

#include <core/Assert.h>

namespace ui
{
    namespace
    {
        constexpr std::array<const char*, (std::size_t)Part::COUNT> PART_NAMES = {
            "plain", "panel", "button", "primary", "text", "title", "heading", "hint", "tag", "image", "slider", "switch",
            "picker", "text_box", "bar", "track", "fill", "knob", "switch_track", "switch_knob", "arrow", "field", "caret", "selection", "bar_fill", "bar_trail", "focus", "scroll", "dim", "loading"
        };

        // What the bases differ in. The rest follows from these.
        struct Recipe
        {
            float round = 12.0f; // Of buttons; panels are rounder
            float border = 1.0f;
            Color borderColor{};
            Color panel{};
            Color button{};
            Color well{}; // Sunk parts, such as a slider's track
            Color shadow{};
            float shadowSize = 0.0f;
            Vector2 shadowShift{};
            float lift = 1.0f; // Scale of a button that's pointed at
            Vector2 sink{}; // Where a pressed button goes
            Color primaryText = engine::WHITE;
            bool isUpper = false;
            bool hasGlow = false;
            bool hasSolidShadow = false; // Buttons stand on their shadow
            Move enter;
        };

        struct Palette
        {
            Color accent;
            Color second;
            Color surface;
            Color ink;
            Color shade;
            Color good;
            Color bad;
        };

        Palette getPalette(const Theme& colors)
        {
            CORE_ASSERT(colors.getColor("ink").a > 0);
            return { colors.getColor("accent"), colors.getColor("second"), colors.getColor("surface"), colors.getColor("ink"),
                     colors.getColor("shade"), colors.getColor("good"), colors.getColor("bad") };
        }

        Recipe makeRecipe(Base base, const Palette& colors)
        {
            Recipe recipe;
            recipe.enter = { Entrance::RISE, 0.35f, 18.0f, Ease::OUT };
            switch (base)
            {
            case Base::GLASS:
                recipe = { 12.0f, 1.0f, fade(colors.ink, 0.14f), fade(colors.surface, 0.72f), fade(colors.ink, 0.09f), fade(colors.ink, 0.14f),
                           fade(colors.shade, 0.45f), 34.0f, { 0.0f, 10.0f }, 1.03f, {}, engine::WHITE, false, true, false, recipe.enter };
                break;
            case Base::FLAT:
                recipe = { 6.0f, 0.0f, engine::BLANK, colors.surface, mix(colors.surface, colors.ink, 0.12f), mix(colors.surface, colors.ink, 0.2f),
                           engine::BLANK, 0.0f, {}, 1.0f, {}, engine::WHITE, false, false, false, { Entrance::FADE, 0.2f, 0.0f, Ease::OUT } };
                break;
            case Base::ARCADE:
                recipe = { 14.0f, 3.0f, colors.shade, colors.surface, mix(colors.surface, colors.ink, 0.22f), mix(colors.surface, colors.shade, 0.6f),
                           colors.shade, 0.0f, { 0.0f, 5.0f }, 1.05f, { 0.0f, 4.0f }, engine::WHITE, true, false, true,
                           { Entrance::POP, 0.45f, 0.0f, Ease::BACK } };
                break;
            case Base::PAPER:
                recipe = { 10.0f, 1.0f, fade(colors.ink, 0.12f), colors.surface, mix(colors.surface, colors.ink, 0.05f), fade(colors.ink, 0.12f),
                           fade(colors.shade, 0.22f), 22.0f, { 0.0f, 6.0f }, 1.02f, {}, engine::WHITE, false, false, false, recipe.enter };
                break;
            }
            CORE_ASSERT(recipe.lift > 0.0f);
            CORE_ASSERT(recipe.enter.seconds > 0.0f);
            return recipe;
        }

        void setEveryLook(Style& style, const Look& look)
        {
            CORE_ASSERT(look.scale > 0.0f);
            style.normal = look;
            style.on = look;
            style.hover = look;
            style.pressed = look;
            style.disabled = look;
        }

        Look makeFill(Color from, Color to, float angle, float round)
        {
            CORE_ASSERT(round >= 0.0f);
            Look look;
            look.fill = from;
            look.fillEnd = to;
            look.fillAngle = angle;
            look.corners = roundAll(round);
            return look;
        }

        Style makeButton(const Recipe& recipe, const Look& face)
        {
            Style style;
            Look look = face;
            look.border = recipe.borderColor;
            look.borderWidth = recipe.border;
            if (recipe.hasSolidShadow)
            {
                look.shadow = recipe.shadow;
                look.shadowShift = recipe.shadowShift;
            }
            setEveryLook(style, look);
            matchFill(style);
            style.hover.scale = recipe.lift;
            style.pressed.scale = recipe.hasSolidShadow ? 1.0f : 0.97f;
            style.pressed.shift = recipe.sink;
            style.pressed.shadowShift = look.shadowShift - recipe.sink;
            style.disabled.text = fade(look.text, 0.4f);
            CORE_ASSERT(style.hover.scale > 0.0f);
            style.padding = { 22.0f, 10.0f };
            style.gap = 8.0f;
            style.size = { 0.0f, 46.0f };
            style.text = { 20.0f, recipe.isUpper ? 0.04f : 0.0f, recipe.isUpper, TextAlign::MIDDLE };
            style.enter = recipe.enter;
            return style;
        }

        void addButtons(PartStyles& styles, const Recipe& recipe, const Palette& colors)
        {
            Look face = makeFill(recipe.button, recipe.button, 90.0f, recipe.round);
            face.text = colors.ink;
            Style button = makeButton(recipe, face);
            button.on.fill = fade(colors.accent, 0.75f); // For one of several that's chosen
            button.on.fillEnd = button.on.fill;
            button.on.text = recipe.primaryText;
            button.on.border = colors.accent;
            styles[(std::size_t)Part::BUTTON] = button;
            face = makeFill(colors.accent, colors.second, 20.0f, recipe.round);
            face.text = recipe.primaryText;
            Style primary = makeButton(recipe, face);
            if (recipe.hasGlow)
            {
                for (Look* pLook : { &primary.normal, &primary.on, &primary.hover, &primary.pressed })
                {
                    pLook->shadow = fade(colors.accent, 0.45f);
                    pLook->shadowSize = 18.0f;
                    pLook->shadowShift = { 0.0f, 4.0f };
                }
                primary.hover.shadowSize = 28.0f;
            }
            styles[(std::size_t)Part::PRIMARY] = primary;

            // Settings are rows that light up, with their controls on the right
            for (const Part part : { Part::SLIDER, Part::SWITCH, Part::PICKER, Part::TEXT_BOX })
            {
                Style& row = styles[(std::size_t)part];
                Look look = makeFill(fade(colors.ink, 0.0f), fade(colors.ink, 0.0f), 90.0f, recipe.round);
                look.text = colors.ink;
                setEveryLook(row, look);
                row.hover.fill = fade(colors.ink, 0.07f);
                row.hover.fillEnd = row.hover.fill;
                row.pressed = row.hover;
                row.disabled.text = fade(colors.ink, 0.4f);
                row.padding = { 12.0f, 8.0f };
                row.size = { 0.0f, part == Part::SLIDER ? 58.0f : 46.0f };
                row.text = { 18.0f, 0.0f, recipe.isUpper, TextAlign::LEFT };
                row.enter = recipe.enter;
            }
            CORE_ASSERT(styles[(std::size_t)Part::SLIDER].size.y > 0.0f);
        }

        void addControls(PartStyles& styles, const Recipe& recipe, const Palette& colors)
        {
            constexpr float PILL = 100.0f;
            const auto setPart = [&styles](Part part, const Look& look, Vector2 size)
            {
                setEveryLook(styles[(std::size_t)part], look);
                styles[(std::size_t)part].size = size;
            };
            const float edge = recipe.hasSolidShadow ? 2.0f : 0.0f;
            const auto withEdge = [edge, &colors](Look look)
            {
                look.border = colors.shade;
                look.borderWidth = edge;
                return look;
            };
            setPart(Part::TRACK, withEdge(makeFill(recipe.well, recipe.well, 90.0f, PILL)), { 0.0f, recipe.hasSolidShadow ? 12.0f : 6.0f });
            setPart(Part::FILL, withEdge(makeFill(colors.accent, colors.second, 0.0f, PILL)), {});
            Look knob = makeFill(engine::WHITE, engine::WHITE, 90.0f, PILL);
            knob.shadow = fade(colors.shade, 0.35f);
            knob.shadowSize = recipe.hasSolidShadow ? 0.0f : 6.0f;
            knob.shadowShift = { 0.0f, 2.0f };
            setPart(Part::KNOB, withEdge(knob), { 20.0f, 20.0f });
            styles[(std::size_t)Part::KNOB].hover.scale = 1.15f;
            styles[(std::size_t)Part::KNOB].pressed.scale = 1.3f;
            setPart(Part::SWITCH_TRACK, withEdge(makeFill(recipe.well, recipe.well, 0.0f, PILL)), { 48.0f, 26.0f });
            styles[(std::size_t)Part::SWITCH_TRACK].on = withEdge(makeFill(colors.accent, colors.second, 0.0f, PILL));
            setPart(Part::SWITCH_KNOB, withEdge(knob), { 20.0f, 20.0f });
            setPart(Part::ARROW, makeFill(fade(colors.ink, 0.6f), fade(colors.ink, 0.6f), 90.0f, PILL), { 10.0f, 2.5f });
            styles[(std::size_t)Part::ARROW].hover = makeFill(colors.accent, colors.accent, 90.0f, PILL);
            styles[(std::size_t)Part::ARROW].pressed = styles[(std::size_t)Part::ARROW].hover;

            setPart(Part::BAR, withEdge(makeFill(recipe.well, recipe.well, 90.0f, PILL)), { 160.0f, 12.0f });
            setPart(Part::BAR_FILL, makeFill(colors.accent, colors.second, 0.0f, PILL), {});
            setPart(Part::BAR_TRAIL, makeFill(fade(colors.ink, 0.5f), fade(colors.ink, 0.5f), 0.0f, PILL), {});
            setPart(Part::SCROLL, makeFill(fade(colors.ink, 0.35f), fade(colors.ink, 0.35f), 90.0f, PILL), { 4.0f, 0.0f });
            Look focus = makeFill(engine::BLANK, engine::BLANK, 90.0f, 0.0f);
            focus.border = recipe.hasSolidShadow ? engine::WHITE : colors.accent;
            focus.borderWidth = recipe.hasSolidShadow ? 3.0f : 2.0f;
            setPart(Part::FOCUS, focus, {});
            styles[(std::size_t)Part::FOCUS].padding = { 4.0f, 4.0f };
            CORE_ASSERT(styles[(std::size_t)Part::KNOB].size.x > 0.0f);
        }

        void addTyping(PartStyles& styles, const Recipe& recipe, const Palette& colors)
        {
            Style& field = styles[(std::size_t)Part::FIELD];
            Look look = makeFill(recipe.well, recipe.well, 90.0f, recipe.round * 0.6f);
            look.border = recipe.hasSolidShadow ? colors.shade : fade(colors.ink, 0.2f);
            look.borderWidth = recipe.hasSolidShadow ? 2.0f : 1.0f;
            setEveryLook(field, look);
            field.hover.border = recipe.hasSolidShadow ? colors.shade : fade(colors.ink, 0.45f);
            for (Look* pLook : { &field.on, &field.pressed })
            {
                pLook->border = colors.accent;
                pLook->borderWidth = 2.0f;
            }
            field.padding = { 10.0f, 0.0f };
            setEveryLook(styles[(std::size_t)Part::CARET], makeFill(colors.ink, colors.ink, 90.0f, 1.0f));
            styles[(std::size_t)Part::CARET].size = { 2.0f, 0.0f };
            const Color selected = fade(colors.accent, 0.55f);
            setEveryLook(styles[(std::size_t)Part::SELECTION], makeFill(selected, selected, 90.0f, 3.0f));
            CORE_ASSERT(look.borderWidth > 0.0f);
            CORE_ASSERT(field.padding.x > 0.0f);
        }

        void addPanels(PartStyles& styles, const Recipe& recipe, const Palette& colors)
        {
            Look face = makeFill(recipe.panel, recipe.panel, 90.0f, recipe.round * 1.75f);
            face.border = recipe.borderColor;
            face.borderWidth = recipe.border;
            face.shadow = recipe.shadow;
            face.shadowSize = recipe.shadowSize;
            face.shadowShift = recipe.shadowShift;
            Style& panel = styles[(std::size_t)Part::PANEL];
            setEveryLook(panel, face);
            panel.padding = { 24.0f, 24.0f };
            panel.gap = 12.0f;
            panel.enter = recipe.enter;

            Style& tag = styles[(std::size_t)Part::TAG];
            face.corners = roundAll(recipe.round);
            face.shadowSize /= 2.0f;
            face.text = colors.ink;
            setEveryLook(tag, face);
            tag.padding = { 14.0f, 8.0f };
            tag.gap = 10.0f;
            tag.text = { 18.0f, 0.0f, recipe.isUpper, TextAlign::LEFT };
            tag.enter = recipe.enter;

            Look dim = makeFill(fade(colors.shade, 0.55f), fade(colors.shade, 0.55f), 90.0f, 0.0f);
            setEveryLook(styles[(std::size_t)Part::DIM], dim);
            styles[(std::size_t)Part::DIM].enter = { Entrance::FADE, 0.2f };
            Look loading = dim;
            loading.fill = mix(colors.surface, colors.shade, 0.5f);
            loading.fill.a = 255;
            setEveryLook(styles[(std::size_t)Part::LOADING], loading);
            setEveryLook(styles[(std::size_t)Part::IMAGE], makeFill(engine::WHITE, engine::WHITE, 90.0f, 0.0f));
            CORE_ASSERT(panel.gap >= 0.0f);
            CORE_ASSERT(tag.text.size > 0.0f);
        }

        void addTexts(PartStyles& styles, const Recipe& recipe, const Palette& colors)
        {
            const auto setText = [&styles, &recipe](Part part, Color color, float size, TextAlign align)
            {
                Style& style = styles[(std::size_t)part];
                Look look;
                look.text = color;
                setEveryLook(style, look);
                style.disabled.text = fade(color, 0.4f);
                style.text = { size, 0.0f, recipe.isUpper, align };
                style.enter = recipe.enter;
            };
            setText(Part::PLAIN, colors.ink, 18.0f, TextAlign::LEFT);
            styles[(std::size_t)Part::PLAIN].gap = 12.0f;
            styles[(std::size_t)Part::PLAIN].enter = {};
            setText(Part::TEXT, colors.ink, 18.0f, TextAlign::LEFT);
            setText(Part::HINT, fade(colors.ink, 0.6f), 16.0f, TextAlign::MIDDLE);
            setText(Part::HEADING, colors.ink, 30.0f, TextAlign::MIDDLE);
            setText(Part::TITLE, colors.ink, 72.0f, TextAlign::MIDDLE);
            for (const Part part : { Part::HEADING, Part::TITLE })
            {
                styles[(std::size_t)part].usesTitleFont = true;
                if (recipe.hasSolidShadow)
                {
                    Style& style = styles[(std::size_t)part];
                    style.normal.textShadow = colors.shade;
                    style.normal.textShadowShift = { 0.0f, style.text.size * 0.07f };
                }
            }
            CORE_ASSERT(styles[(std::size_t)Part::TITLE].text.size > 0.0f);
        }
    }

    const char* getPartName(Part part)
    {
        CORE_ASSERT((std::size_t)part < PART_NAMES.size());
        return PART_NAMES[(std::size_t)part];
    }

    std::vector<NamedColor> getBaseColors(Base base)
    {
        constexpr Color GOOD = { 74, 222, 128, 255 };
        constexpr Color BAD = { 248, 81, 97, 255 };
        switch (base)
        {
        case Base::GLASS:
            return { { "accent", { 92, 124, 250, 255 } }, { "second", { 168, 85, 247, 255 } }, { "surface", { 18, 22, 36, 255 } },
                     { "ink", { 240, 243, 255, 255 } }, { "shade", { 3, 5, 14, 255 } }, { "good", GOOD }, { "bad", BAD } };
        case Base::FLAT:
            return { { "accent", { 38, 132, 255, 255 } }, { "second", { 38, 132, 255, 255 } }, { "surface", { 30, 33, 39, 255 } },
                     { "ink", { 236, 238, 242, 255 } }, { "shade", { 0, 0, 0, 255 } }, { "good", GOOD }, { "bad", BAD } };
        case Base::ARCADE:
            return { { "accent", { 255, 122, 41, 255 } }, { "second", { 255, 72, 88, 255 } }, { "surface", { 74, 58, 130, 255 } },
                     { "ink", { 255, 250, 236, 255 } }, { "shade", { 28, 18, 56, 255 } }, { "good", GOOD }, { "bad", BAD } };
        case Base::PAPER:
            return { { "accent", { 214, 88, 62, 255 } }, { "second", { 214, 88, 62, 255 } }, { "surface", { 252, 249, 242, 255 } },
                     { "ink", { 46, 42, 38, 255 } }, { "shade", { 60, 44, 28, 255 } }, { "good", { 62, 142, 88, 255 } }, { "bad", { 196, 58, 58, 255 } } };
        }
        CORE_ASSERT(base <= Base::PAPER);
        return {};
    }

    void matchFill(Style& style)
    {
        const Look& normal = style.normal;
        CORE_ASSERT(normal.scale > 0.0f);
        // Something see-through shows more when it's pointed at, as making it lighter would hardly be seen
        const auto light = [](Color color)
        {
            return color.a < 100 ? fade(color, (float)color.a * 2.0f / 255.0f) : engine::brighten(color, 0.14f);
        };
        style.hover.fill = light(normal.fill);
        style.hover.fillEnd = light(normal.fillEnd);
        style.pressed.fill = engine::brighten(normal.fill, -0.12f);
        style.pressed.fillEnd = engine::brighten(normal.fillEnd, -0.12f);
        style.on.fill = normal.fill;
        style.on.fillEnd = normal.fillEnd;
        style.disabled.fill = fade(normal.fill, (float)normal.fill.a / 255.0f * 0.5f);
        style.disabled.fillEnd = fade(normal.fillEnd, (float)normal.fillEnd.a / 255.0f * 0.5f);
    }

    PartStyles makeBaseStyles(Base base, const Theme& colors)
    {
        PartStyles styles;
        const Palette palette = getPalette(colors);
        const Recipe recipe = makeRecipe(base, palette);
        addPanels(styles, recipe, palette);
        addTexts(styles, recipe, palette);
        addButtons(styles, recipe, palette);
        addControls(styles, recipe, palette);
        addTyping(styles, recipe, palette);
        CORE_ASSERT(styles[(std::size_t)Part::BUTTON].size.y > 0.0f);
        return styles;
    }
}
