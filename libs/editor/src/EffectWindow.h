#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <imgui.h>

#include <engine/Texture.h>

#include "EffectPreview.h"
#include "editor/EffectFiles.h"
#include "editor/Window.h"

namespace editor
{
    // For making sparks, smoke, magic and weather: the effects that are open, what they're made of, and how they look as they play
    class EffectWindow : public Window
    {
    public:
        static constexpr const char* TITLE = "Effect Editor";

        EffectWindow();

        void onDraw() override;
        void onUpdate(float dt) override;
        [[nodiscard]] bool hasKeys(int shortcut) const override;
        void onSave(core::Data& data) const override;
        void onLoad(const core::Data& data) override;

        // Lets someone pick what to begin with, and what in the Library it's for
        void startNew(const std::string& name, const std::string& thing);
        // How the one in front is tried out
        EffectPreview& getPreview() { return mPreview; }

    private:
        friend struct EffectTester; // In tests/EditorEffectTests.cpp

        using Open = EffectFiles::Open;
        using Layer = engine::ParticleSettings;
        static constexpr int NOT_ONE = -2; // Neither a layer nor the light

        EffectFiles& getEffects() const;
        void useLater(const std::string& command, const std::vector<std::pair<std::string, core::Data>>& values);
        // What couldn't be done is shown for a moment
        void tell(const EffectDraft::Done& done);

        // In EffectWindow.cpp
        void drawTabs();
        void drawTab(Open& effect, bool isMoved, const std::string& shown);
        void drawFileButtons(const Open& effect);
        void drawOpen();
        void drawStart();
        void drawOthers();
        void drawNew();
        void fillGallery();
        void drawElsewhere(Open& effect);
        void drawWork(Open& effect);
        void drawWays();
        void readKeys(Open& effect);

        // In EffectLayers.cpp
        void drawLayers(EffectDraft& draft);
        void drawLayer(EffectDraft& draft, int layer);
        void drawLayerMenu(EffectDraft& draft, int layer);
        void drawAdding(EffectDraft& draft);
        void drawWhole(EffectDraft& draft);
        void drawTimes(EffectDraft& draft);
        void drawTime(EffectDraft& draft, int layer, float left, float wide, float whole);
        void dragTime(EffectDraft& draft, int layer, float seconds);

        // In EffectPanel.cpp. Each writes to the layer that's chosen.
        void drawPanel(EffectDraft& draft);
        void drawLight(EffectDraft& draft);
        void drawLooks(EffectDraft& draft, const Layer& layer);
        void drawPictures(EffectDraft& draft, const Layer& layer);
        void drawChoosing(EffectDraft& draft);
        void drawColors(EffectDraft& draft, const Layer& layer);
        void drawSizes(EffectDraft& draft, const Layer& layer);
        // What's dragged along them. True when that changed them.
        [[nodiscard]] bool drawColorStops(std::vector<engine::ParticleColor>& colors, ImVec2 corner, float wide);
        [[nodiscard]] bool drawSizeDots(std::vector<engine::ParticleGrowth>& sizes, const engine::Rectangle& graph, float top);
        void drawMany(EffectDraft& draft, const Layer& layer);
        void drawPlace(EffectDraft& draft, const Layer& layer);
        void drawMovement(EffectDraft& draft, const Layer& layer);
        void set(EffectDraft& draft, const char* pName, const core::Data& given);
        void editNumber(EffectDraft& draft, const char* pName, const char* pLabel, float value, float low, float high, const char* pFormat);
        void editRange(EffectDraft& draft, const char* pName, const char* pLabel, engine::ParticleRange value, float step, const char* pFormat);
        void editFlag(EffectDraft& draft, const char* pName, const char* pLabel, bool isOn);
        // Buttons side by side, each with how its choice is written
        void editChoice(EffectDraft& draft, const char* pName, const char* pLabel, std::size_t chosen, std::initializer_list<std::pair<const char*, const char*>> choices);

        // A size or a part of the bars that the mouse holds
        struct Held
        {
            int stop = -1;
            int layer = 0;
            bool isEnd = false; // How long it goes on for, rather than when it begins
            float from = 0.0f; // Seconds, as it was
            float top = 0.0f; // Of the sizes
        };

        EffectPreview mPreview;
        EffectGallery mGallery;
        engine::Texture mPictures; // Those that are always there
        std::vector<std::function<void()>> mLater; // Until everything is drawn, as they can close what's being drawn
        unsigned int mGesture = 1; // Another once nothing is held
        std::optional<engine::EffectDesign> mBase; // Before all of it was changed together
        EffectDraft::Whole mWhole;
        Held mHeld;
        int mColor = 0; // Of its colours, the one that's changed
        int mRenamed = NOT_ONE; // The layer whose name is being typed
        std::string mName;
        bool mIsStarting = false; // Picking something to begin with, though others are open
        bool mIsNewWanted = false;
        std::string mNewName;
        std::string mNewThing;
        std::string mNewFrom;
        std::string mSearch;
        std::string mShownTab; // Which was in front, to notice another
        bool mHasFocus = false;
        std::string mTold;
        float mToldFor = 0.0f; // Seconds left
    };
}
