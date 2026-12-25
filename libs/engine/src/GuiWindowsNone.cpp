#include "GuiWindows.h"

// For phones, headsets and browsers, which show one window
namespace engine
{
    struct GuiWindows::State
    {
    };

    GuiWindows::GuiWindows() = default;
    GuiWindows::~GuiWindows() = default;

    void GuiWindows::start()
    {
    }

    void GuiWindows::stop()
    {
    }

    void GuiWindows::beginFrame(float)
    {
    }

    void GuiWindows::draw()
    {
    }

    void GuiWindows::show()
    {
    }

    Image GuiWindows::read(unsigned int) const
    {
        return Image();
    }
}
