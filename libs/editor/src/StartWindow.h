#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "editor/Editor.h"
#include "editor/Tasks.h"
#include "editor/Window.h"

namespace editor
{
    // Where to begin, in the words of whoever works here: what waits for them, what they can do and how, and what each of
    // the windows is for. The first time it asks what they do.
    class StartWindow : public Window
    {
    public:
        StartWindow();

        void onDraw() override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // Shows how that's done, whoever usually does it
        void openTask(const std::string& name);

    private:
        friend struct EditorTester;

        void drawQuestion();
        void drawWaiting(Role role);
        void drawTasks(Role role);
        void drawTask(const Task& task);
        void drawButton(const Task& task);
        void drawWindows();
        void useLater(const std::string& command, const std::vector<std::pair<std::string, std::string>>& values = {});

        std::string mTask; // The one that's open, or empty
        bool mIsSought = false; // It's still to be scrolled to
        std::optional<Role> mShownFor{}; // Whose tasks were drawn last
        std::vector<Editor::Waiting> mWaiting;
        std::optional<Role> mWaitingFor{}; // Whose those are
        int mWaitingVersion = -1; // Of the Library
        std::vector<std::function<void()>> mLater; // What was asked for while drawing, for after it
    };
}
