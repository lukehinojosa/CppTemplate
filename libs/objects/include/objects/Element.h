#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <core/Data.h>
#include <engine/Texture.h>
#include <ui/Canvas.h>

#include "Component.h"

namespace objects
{
    class Canvas;

    // Anything on a Canvas, which its object has to be inside. It goes after those above it in the Hierarchy, in the same row or
    // column. After changing its values in code, call onChanged().
    class Element : public Component
    {
    public:
        std::string style; // One of the theme's, or empty for the usual
        ui::Anchor anchor = ui::Anchor::TOP_LEFT; // Straight on the canvas or in a stack
        engine::Vector2 offset{};
        engine::Vector2 size{}; // 0 for as much as it needs
        float share = 0.0f; // Of the room left over in its row or column
        std::string shownWhile; // A value's name: only while it's yes or more than nothing, or the other way round after a !

        void visit(Properties& values) override;
        void onChanged() override { mIsChanged = true; }
        Element* getElement() override { return this; }
        [[nodiscard]] bool isLaidOut() const override { return true; }

        // Which one it is for ui::Canvas, or ui::ROOT while it isn't on any
        ui::Id getNumber() const { return mNumber; }
        // The one it's on, or null
        Canvas* findCanvas() const;
        // Whether where it goes is up to its anchor and offset, rather than to a row or column
        [[nodiscard]] bool isFree() const;

    protected:
        // Adds it to the canvas, straight in its root
        virtual ui::Id make(ui::Canvas& kit) = 0;
        // Has its values be as they are here, once they've changed
        virtual void apply(ui::Canvas& kit);
        // Every frame. False when it has nothing to show, so it isn't there.
        [[nodiscard]] virtual bool refresh(ui::Canvas& /*kit*/) { return true; }
        // What the player did to it
        virtual void use(ui::Canvas& /*kit*/) {}
        virtual std::string_view getUsualStyle() const = 0;

        // Text with values in it. Nothing while one is missing, though the editor shows it as it's written.
        std::optional<std::string> fill(const std::string& text) const;
        // What it is, or in the editor what it starts as
        std::optional<NamedValue> findValue(std::string_view name) const;
        // For a condition such as shownWhile. An empty one always holds, and so does any in the editor.
        [[nodiscard]] bool holds(const std::string& condition) const;
        // The names there are, to pick from in the editor
        Hints hintValue(std::string_view help) const;

    private:
        friend class Canvas;

        ui::Id mNumber = ui::ROOT;
        bool mIsChanged = true;
    };

    // Others inside it one under another, side by side, or each where its anchor says
    class Panel : public Element
    {
    public:
        static constexpr const char* TYPE = "Panel";

        ui::Flow flow = ui::Flow::COLUMN;
        float gap = -1.0f; // Less than 0 for the style's
        bool scrolls = false; // When more is in it than fits its height

        void visit(Properties& values) override;

    protected:
        ui::Id make(ui::Canvas& kit) override;
        void apply(ui::Canvas& kit) override;
        std::string_view getUsualStyle() const override { return "panel"; }
    };

    // Words, with values such as {coins} in them, or what the language has for "@menu.play"
    class Text : public Element
    {
    public:
        static constexpr const char* TYPE = "Text";

        std::string text = "Text";

        void visit(Properties& values) override;

    protected:
        ui::Id make(ui::Canvas& kit) override;
        [[nodiscard]] bool refresh(ui::Canvas& kit) override;
        std::string_view getUsualStyle() const override { return "text"; }
    };

    class Picture : public Element
    {
    public:
        static constexpr const char* TYPE = "Picture";

        std::string file;

        void visit(Properties& values) override;
        void onPrepare(engine::Loader& loader) override;

    protected:
        ui::Id make(ui::Canvas& kit) override;
        void apply(ui::Canvas& kit) override;
        std::string_view getUsualStyle() const override { return "image"; }

    private:
        engine::Texture mTexture;
        std::string mLoaded;
    };

    // How full a value is, such as {health} of its most. It isn't there while the value isn't.
    class Bar : public Element
    {
    public:
        static constexpr const char* TYPE = "Bar";

        std::string value;

        void visit(Properties& values) override;

    protected:
        ui::Id make(ui::Canvas& kit) override;
        [[nodiscard]] bool refresh(ui::Canvas& kit) override;
        std::string_view getUsualStyle() const override { return "bar"; }
    };

    // Room between others
    class Space : public Element
    {
    public:
        static constexpr const char* TYPE = "Space";

        float room = 10.0f;

        void visit(Properties& values) override;

    protected:
        ui::Id make(ui::Canvas& kit) override;
        void apply(ui::Canvas& kit) override;
        std::string_view getUsualStyle() const override { return "plain"; }
    };
}
