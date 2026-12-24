#pragma once

#include <string>
#include <vector>

#include "ValueEditor.h"
#include "editor/ProjectSettings.h"
#include "editor/Window.h"

namespace editor
{
    // What the project is called, and everything in its settings files
    class SettingsWindow : public Window
    {
    public:
        SettingsWindow();

        void onDraw() override;

    private:
        void drawDetails();
        void drawDetail(const char* pLabel, const char* pKey, const std::string& now, const char* pHelp);
        void drawFiles();
        void drawValues();
        // Those from one to before another, which are in the same section
        void drawSection(const std::vector<ProjectSettings::Value>& values, std::size_t from, std::size_t to);
        void drawValue(const ProjectSettings::Value& value);
        void drawAdding();
        void drawLabel(const std::string& label, const std::string& help) const;
        // Has the editor change it once it's let go of
        void change(const std::string& key, const ValueEditor::Answer& answer);

        ValueEditor mValues;
        std::string mFile; // Which of them is shown
        std::string mSearch;
        std::string mSearchToAdd;
        std::string mChanged; // The setting being dragged or typed
        core::Data mPending; // What to
    };
}
