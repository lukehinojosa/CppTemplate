#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "editor/Library.h"
#include "editor/Window.h"

struct ImVec2;

namespace editor
{
    // All the things of the game by category, whichever files they're made of, with what each of them still needs and what
    // people have asked each other for
    class LibraryWindow : public Window
    {
    public:
        LibraryWindow();

        void onDraw() override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // Only what still needs something from them, or everything
        void showNeeds(std::optional<Role> role);
        // As the New button does, from one of the ready-made ones or from nothing
        void startNew(const std::string& from);

    private:
        friend struct EditorTester;

        void drawCategories();
        void drawCategory(const std::string& name, const std::string& label, const std::string& help, std::size_t count);
        void drawBar();
        void drawCards();
        void drawCard(const Thing& thing);
        // One for each part, by how it stands
        static void drawDots(const Thing& thing, ImVec2 middle);
        void drawMenu(const Thing& thing);
        void drawRequests();
        void drawRequest(const Request& request);
        void drawNewThing();
        void drawStarts();
        void drawNewCategory();
        void findShown();
        [[nodiscard]] bool isIn(const Thing& thing, const std::string& category) const;
        void useLater(const std::string& command, const std::vector<std::pair<std::string, std::string>>& values);

        std::string mCategory; // Its name, or empty for everything
        std::string mSearch;
        bool mIsOnlyNeeding = false;
        std::optional<Role> mRole{}; // Whose needs those are
        std::vector<Thing> mShown;
        std::string mNewName;
        std::vector<std::string> mNewKinds;
        std::string mNewView = "side";
        std::string mNewFrom; // The ready-made one, or empty
        bool mIsNewWanted = false; // To be asked about, from the next frame
        Category mNewCategory;
        bool mIsCategoryWanted = false; // To be changed, from the next frame
        std::vector<std::function<void()>> mLater; // What was asked for while drawing, for after it
    };
}
