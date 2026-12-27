#pragma once

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include <engine/Audio.h>
#include <objects/World.h>

#include "ValueEditor.h"
#include "editor/Library.h"
#include "editor/Window.h"

namespace editor
{
    // All that one thing in the Library is made of, part by part, with whoever sees to each: how it looks, what it does, what
    // it's heard doing. Anyone can add to it here, or ask someone else to.
    class CardWindow : public Window
    {
    public:
        CardWindow();

        void onDraw() override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // By its path
        void setThing(const std::string& path);
        const std::string& getThing() const { return mPath; }
        // A drawing by itself has become a prefab
        void noteMoved(const std::string& from, const std::string& to);
        // Files from another program, each for the part it fits. False when nothing is shown to add them to.
        [[nodiscard]] bool take(const std::vector<std::string>& files);

    private:
        friend struct EditorTester;

        // What's being picked in the list that's open, and what for
        struct Picking
        {
            Part part = Part::LOOKS;
            std::string replaced{}; // The component, as commands name it
            std::string request{};
            std::string at{};
            bool isNew = false;
        };
        struct Option
        {
            std::string what; // As commands have it
            std::string label;
            std::string help{};
            std::string heading{}; // Of those from here on, if they have one
            bool isHelpShown = false; // Under it, rather than once it's pointed at
        };

        void drawTop(const Thing& thing);
        void drawKinds(const Thing& thing);
        void drawKindMenu(const Thing& thing);
        void drawPart(const Thing& thing, const PartLabel& label);
        // To hear a sound, or to change an effect
        void drawFileButton(const ThingLine& line);
        void drawLine(const Thing& thing, const ThingLine& line);
        // What's said of a line, next to its name if it fits there
        static void drawAbout(const ThingLine& line, bool isBesideName);
        // When a sound or an effect goes off, to change
        void drawWhen(const Thing& thing, const ThingLine& line);
        // Each of the moments there are for that, as it's shown and as commands have it
        std::vector<std::pair<std::string, std::string>> listMoments(const Thing& thing);
        // How loud a sound is and the like, folded away
        void drawMore(const Thing& thing, const ThingLine& line);
        // What it's set to, to change right there
        void drawBehaviour(const Thing& thing, const ThingLine& line);
        void drawSettings(const Thing& thing, const ThingLine& line, objects::Object& component);
        void keepSetting(const std::string& path, const Library::Setting& setting);
        static void write(const objects::Property& property, const ValueEditor::Answer& answer);
        // All of it as it is now, to read and set its values, or null for a file that isn't part of anything yet
        objects::GameObject* findShown(const Thing& thing);
        void drawRequests(const Thing& thing, const PartLabel& label);
        // What can be done about a part by whoever sees to it
        void drawButtons(const Thing& thing, const PartLabel& label);
        // The file of that part, if it's from one, in the Import window
        void drawDrawing(const Thing& thing);
        void drawOpen(const Thing& thing, Part part);
        void drawBottom(const Thing& thing);
        void drawPicker();
        // Whether it was clicked
        [[nodiscard]] bool drawOption(const Option& option);
        std::vector<Option> listOptions(Part part);
        std::vector<Option> listFiles(bool isSound);
        // By the names that the project's settings have for them, such as "sounds"
        std::vector<Option> listFromSettings(const std::string& section);
        void pick(const Picking& picking);
        void add(const Picking& picking, const std::string& what);
        // Once drawing is over, as it changes what's drawn
        void useLater(const std::string& command, const std::vector<std::pair<std::string, std::string>>& values);
        // Whatever was just drawn takes files, in place of a line or for a request
        void takeFiles(const Picking& picking);
        void hear(const std::string& file);

        std::string mPath;
        std::string mSearch;
        Picking mPicking;
        std::vector<Option> mOptions;
        std::vector<std::function<void()>> mLater;
        engine::AudioManager mAudio; // To hear a sound right here
        std::string mHeard;
        ValueEditor mValues;
        std::unique_ptr<objects::World> mpShown;
        std::string mShownPath;
        int mShownVersion = -1; // Of the Library
        bool mIsChanged = false; // Something is being dragged, and isn't in the file yet
    };
}
