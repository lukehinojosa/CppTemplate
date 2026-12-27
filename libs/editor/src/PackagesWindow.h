#pragma once

#include <functional>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <engine/Texture.h>

#include "editor/PackageMaker.h"
#include "editor/Packages.h"
#include "editor/Window.h"

struct ImVec2;

namespace editor
{
    // Finds packages that others made, adds and updates them, and makes them out of what's in the project
    class PackagesWindow : public Window
    {
    public:
        PackagesWindow();

        void onUpdate(float dt) override;
        void onDraw() override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // In the part for making one, with those chosen
        void startMaking(const std::vector<std::string>& paths);

    private:
        friend struct EditorTester;

        enum class Tab
        {
            FIND,
            MINE,
            MAKE
        };
        void useLater(const std::string& command, const std::vector<std::pair<std::string, std::string>>& values = {}, bool isAsking = false);
        // Text that wraps, in a color
        static void drawWords(const std::string& text, unsigned int color);
        // A picture, or the first letter of a name when there's none
        void drawPicture(const std::string& file, const std::string& name, ImVec2 from, ImVec2 size);
        const engine::Texture* findPicture(const std::string& file);

        // In PackagesWindow.cpp
        void drawTabs();
        void drawAdding();
        void drawSources();
        void drawFind();
        void drawCards(const std::vector<const PackageOffer*>& offers);
        void drawCard(const PackageOffer& offer);
        void drawDetails(const PackageOffer& offer);
        void drawDoings(const PackageOffer& offer);
        // The version that's out, or nothing when the project has the newest or none
        std::string findNewer(const std::string& id) const;
        void drawFacts(const PackageInfo& info, const std::string& inside);
        // What it's doing, what went wrong the last time, or what it has to know
        void drawState();
        void drawCodeQuestion();
        void drawChangesQuestion();

        // In PackagesMine.cpp
        void drawMine();
        void drawRow(const AddedPackage& added);
        void askToRemove(const AddedPackage& added);

        // In PackagesMaking.cpp
        void drawMaking();
        void drawChoices();
        void drawGathered();
        void drawAbout();
        void drawInto();
        void drawMade();
        void gather();
        void make();

        Tab mTab = Tab::FIND;
        std::optional<Tab> mNextTab{};
        std::string mSearch;
        std::string mShown; // The id of the one with its details
        std::string mAddress; // Being typed
        std::string mSourceAddress;
        std::map<std::string, engine::Texture> mPictures;
        std::vector<std::function<void()>> mLater;
        bool mHasAsked = false; // The sources, since it was first seen

        // What's known about those in the project, found again when their files change
        struct Mine
        {
            std::size_t changed = 0;
            std::optional<PackageShelf::Newer> newer{};
        };
        std::map<std::string, Mine> mMine;
        int mMineVersion = -1;
        std::size_t mMineOffers = 0;
        bool mWasBusy = false;

        std::string mProject; // That the rest is for
        std::vector<std::string> mChosen; // Paths of the things to be in the new one
        std::string mChoiceSearch;
        PackageInfo mNew;
        std::string mInto; // A source's name, or empty for a .zip
        PackageMaker::Gathered mGathered;
        int mGatheredVersion = -1; // Of the project's files
    };
}
