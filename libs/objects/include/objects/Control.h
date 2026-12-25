#pragma once

#include <string>
#include <vector>

#include "Canvas.h"
#include "Element.h"

namespace objects
{
    // An Element the player can use
    class Control : public Element
    {
    public:
        std::string label;
        std::string usableWhile; // As shownWhile is, but it's still seen

    protected:
        // Has the label, and whether it can be used
        [[nodiscard]] bool refresh(ui::Canvas& kit) override;
    };

    // The components beside it and above it, up to its Canvas, have onClick() called. The simplest things need no code.
    class Button : public Control
    {
    public:
        static constexpr const char* TYPE = "Button";

        Reference<Canvas> opens;
        bool closes = false; // The canvas it's on
        std::string goesTo; // A scene
        std::string sound; // One of the game's in place of the theme's, or "none"

        Button() { label = "Button"; }
        void visit(Properties& values) override;
        void connect(Events& events) override;
        // In the last update, for asking in onUpdate()
        [[nodiscard]] bool isClicked() const { return mIsClicked; }

    protected:
        ui::Id make(ui::Canvas& kit) override;
        void apply(ui::Canvas& kit) override;
        void use(ui::Canvas& kit) override;
        std::string_view getUsualStyle() const override { return "button"; }

    private:
        bool mIsClicked = false;
    };

    // One that sets something. Tied to a value by its name it shows what that is, whoever changes it, and changes it.
    class Setting : public Control
    {
    public:
        std::string tiedTo;

        // By the player, in the last update
        [[nodiscard]] bool isChanged() const { return mHasChanged; }

    protected:
        [[nodiscard]] bool refresh(ui::Canvas& kit) override;
        void use(ui::Canvas& kit) override;
        // Between it and what the canvas shows
        virtual void show(ui::Canvas& kit, const NamedValue* pTied) = 0;
        virtual core::Data read(const ui::Canvas& kit, const NamedValue* pTied) = 0;

    private:
        bool mHasChanged = false;
    };

    class Slider : public Setting
    {
    public:
        static constexpr const char* TYPE = "Slider";

        float number = 0.0f;
        ui::Range range;

        void visit(Properties& values) override;

    protected:
        ui::Id make(ui::Canvas& kit) override;
        void apply(ui::Canvas& kit) override;
        void show(ui::Canvas& kit, const NamedValue* pTied) override;
        core::Data read(const ui::Canvas& kit, const NamedValue* pTied) override;
        std::string_view getUsualStyle() const override { return "slider"; }
    };

    class Switch : public Setting
    {
    public:
        static constexpr const char* TYPE = "Switch";

        bool isYes = false;

        void visit(Properties& values) override;

    protected:
        ui::Id make(ui::Canvas& kit) override;
        void show(ui::Canvas& kit, const NamedValue* pTied) override;
        core::Data read(const ui::Canvas& kit, const NamedValue* pTied) override;
        std::string_view getUsualStyle() const override { return "switch"; }
    };

    // One of several. A value that has its own choices needs no options, or gets those shown in their place, in the same order.
    class Picker : public Setting
    {
    public:
        static constexpr const char* TYPE = "Picker";

        std::vector<std::string> options;
        int choice = 0; // Counted from 0

        void visit(Properties& values) override;

    protected:
        ui::Id make(ui::Canvas& kit) override;
        void show(ui::Canvas& kit, const NamedValue* pTied) override;
        core::Data read(const ui::Canvas& kit, const NamedValue* pTied) override;
        std::string_view getUsualStyle() const override { return "picker"; }

    private:
        std::vector<std::string> mShown;
    };

    class TextBox : public Setting
    {
    public:
        static constexpr const char* TYPE = "TextBox";

        std::string typed;
        std::string hint; // While it's empty
        int mostLetters = 24;
        bool isSecret = false;

        void visit(Properties& values) override;

    protected:
        ui::Id make(ui::Canvas& kit) override;
        void apply(ui::Canvas& kit) override;
        void show(ui::Canvas& kit, const NamedValue* pTied) override;
        core::Data read(const ui::Canvas& kit, const NamedValue* pTied) override;
        std::string_view getUsualStyle() const override { return "text_box"; }
    };
}
