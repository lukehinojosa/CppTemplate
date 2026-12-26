#pragma once

#include <functional>
#include <string>
#include <vector>

#include <engine/Audio.h>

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
        };

        void drawTop(const Thing& thing);
        void drawKinds(const Thing& thing);
        void drawKindMenu(const Thing& thing);
        void drawPart(const Thing& thing, const PartLabel& label);
        void drawLine(const Thing& thing, const ThingLine& line);
        // What's said of a line, next to its name if it fits there
        static void drawAbout(const ThingLine& line, bool isBesideName);
        // When a sound or an effect goes off, to change
        void drawWhen(const Thing& thing, const ThingLine& line);
        void drawRequests(const Thing& thing, const PartLabel& label);
        // What can be done about a part by whoever sees to it
        void drawButtons(const Thing& thing, const PartLabel& label);
        void drawBottom(const Thing& thing);
        void drawPicker();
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
    };
}
