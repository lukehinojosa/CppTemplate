#pragma once

#include <string>

#include "editor/Window.h"

namespace editor
{
    // Keeps the place of a window that's still to be made, saying what will be in it
    class EmptyWindow : public Window
    {
    public:
        EmptyWindow(std::string title, std::string place, std::string text);
        void onDraw() override;

    private:
        std::string mText;
    };
}
