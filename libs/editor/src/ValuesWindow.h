#pragma once

#include <string>

#include "ValueEditor.h"
#include "editor/Editor.h"
#include "editor/Window.h"

namespace editor
{
    // What the game publishes by name, to watch and change while it plays, and what of it is saved
    class ValuesWindow : public Window
    {
    public:
        ValuesWindow();

        void onDraw() override;
        void onUpdate(float dt) override;

    private:
        void drawTop(bool hasSaved);
        void drawRow(const Editor::ShownValue& value);
        void drawValue(const Editor::ShownValue& value);
        void drawSaved(const Editor::ShownValue& value);
        void drawOwner(const Editor::ShownValue& value);
        // Does what was asked for in any of them
        void act();

        ValueEditor mValues;
        std::string mSearch;
        std::string mForgotten; // What to forget, once everything has been drawn
        std::string mChanged; // And what to change, as anything can happen then
        core::Data mChangedTo;
        bool mIsRead = false; // Whether what's shown as saved is what's in the file
    };
}
