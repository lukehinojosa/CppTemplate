#include "editor/Window.h"

#include <utility>

#include <core/Assert.h>

namespace editor
{
    Window::Window(std::string title, std::string place, std::string help) : mTitle(std::move(title)), mPlace(std::move(place)), mHelp(std::move(help))
    {
        CORE_ASSERT(!mTitle.empty());
        CORE_ASSERT(!mPlace.empty());
    }

    Editor& Window::getEditor() const
    {
        CORE_ASSERT(mpEditor != nullptr);
        return *mpEditor;
    }

    std::vector<WindowMaker>& getWindowMakers()
    {
        static std::vector<WindowMaker> makers;
        return makers;
    }
}
