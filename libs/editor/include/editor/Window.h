#pragma once

#include <array>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <core/Data.h>

namespace editor
{
    class Commands;
    class Editor;

    // A window of the editor. Make a class from this, draw in it with ImGui, and add it with AddWindow. It can then be
    // docked, put in a tab and kept in layouts like the editor's own.
    class Window
    {
    public:
        // Its title, which no other window can have, where it is in the Windows menu, such as "Audio/Music", and what it's for
        // in a few words, for whoever sees it the first time
        Window(std::string title, std::string place, std::string help = {});
        virtual ~Window() = default;
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        const std::string& getTitle() const { return mTitle; }
        const std::string& getPlace() const { return mPlace; }
        const std::string& getHelp() const { return mHelp; }

        // Each frame that it can be seen
        virtual void onDraw() = 0;
        // Each frame, seen or not
        virtual void onUpdate(float /*dt*/) {}
        // Once, as the editor starts, to add what it can be told to do, such as "jukebox play"
        virtual void onCommands(Commands& /*commands*/) {}
        // Before the game's code is let go of, to let go of any objects made with it
        virtual void onCodeGoes() {}
        // Whether a shortcut, such as ImGuiKey_Delete, means something of its own while it has the keyboard, instead of
        // the command that usually has it
        [[nodiscard]] virtual bool hasKeys(int /*shortcut*/) const { return false; }
        // What it should still know the next time the editor starts
        virtual void onSave(core::Data& /*data*/) const {}
        virtual void onLoad(const core::Data& /*data*/) {}

        [[nodiscard]] bool isOpen() const { return mIsOpen; }
        // Whether what's inside goes right up to its edges
        [[nodiscard]] bool isEdgeless() const { return mIsEdgeless; }

    protected:
        // From onCommands() on
        Editor& getEditor() const;
        // Whether it was drawn in the last frame, rather than closed or behind another tab
        [[nodiscard]] bool isSeen() const { return mIsSeen; }

        bool mIsEdgeless = false;
        std::string mBeside; // The title of one to be a tab beside, until it has had a place of its own

    private:
        friend class Editor;

        std::string mTitle;
        std::string mPlace;
        std::string mHelp;
        Editor* mpEditor = nullptr;
        bool mIsOpen = false;
        bool mIsWanted = false; // In front, and with the keyboard
        bool mIsSeen = false; // Rather than closed, or behind another tab
        bool mHasFocus = false;
        std::array<int, 4> mPlaceInWindow{}; // Left, top, width and height, in pixels, in the system's window it's in
        std::array<float, 4> mWhole{}; // The same as ImGui counts them, over all monitors
        unsigned int mViewport = 0; // ImGui's number for that when it isn't the main one
        std::optional<std::array<float, 4>> mFloatAt; // Where it's to be taken out to, from the main window's corner
    };

    using WindowMaker = std::function<std::unique_ptr<Window>()>;

    // Those added by code that has been loaded but not asked for them yet; see GameCode
    std::vector<WindowMaker>& getWindowMakers();

    // Adds a window to the editor, by being in one of its files: const editor::AddWindow<MusicWindow> ADDED;
    template<typename T> class AddWindow
    {
    public:
        AddWindow()
        {
            getWindowMakers().push_back([]() -> std::unique_ptr<Window> { return std::make_unique<T>(); });
        }
    };
}
