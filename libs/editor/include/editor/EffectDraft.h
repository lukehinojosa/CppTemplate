#pragma once

#include <string>
#include <vector>

#include <core/Result.h>
#include <engine/EffectDesign.h>

namespace editor
{
    // An effect that's being worked on, with all that was done to it so that it can be undone
    class EffectDraft
    {
    public:
        using Done = core::Result<bool>;

        static constexpr int LIGHT = -1; // In place of a layer's number, for what the effect shines on
        static constexpr std::size_t MOST_STEPS = 200; // That can be undone

        // Changes to every layer together, each as so many times what it is
        struct Whole
        {
            float size = 1.0f; // And how far it goes, so that it looks the same from further away
            float speed = 1.0f;
            float many = 1.0f;
            float hue = 0.0f; // Degrees that colours are turned by. Greys stay as they are.
        };

        explicit EffectDraft(engine::EffectDesign design) : mDesign(std::move(design)) {}

        const engine::EffectDesign& getDesign() const { return mDesign; }
        // Another number each time it changes
        int getVersion() const { return mVersion; }

        // The layer that's worked on, or LIGHT
        int getChosen() const { return mChosen; }
        [[nodiscard]] bool choose(int layer);
        // By its name or its number from 1, or "light"
        core::Result<int> find(const std::string& name) const;
        std::string getName(int layer) const;

        // Changes with the same gesture are undone together, such as all that comes of one drag. 0 is one by itself.
        void change(engine::EffectDesign design, const std::string& what, unsigned int gesture = 0);
        [[nodiscard]] Done set(int layer, const std::string& name, const core::Data& given, unsigned int gesture = 0);
        // Above the chosen one, and chosen from then on
        [[nodiscard]] Done addLayer(engine::ParticleSettings layer);
        [[nodiscard]] Done copyLayer(int layer);
        void removeLayer(int layer);
        static engine::EffectDesign resize(const engine::EffectDesign& design, const Whole& whole);

        [[nodiscard]] bool undo();
        [[nodiscard]] bool redo();
        // What would be, such as "Speed", or empty when there's nothing
        std::string getUndoName() const { return mPast.empty() ? std::string() : mPast.back().what; }
        std::string getRedoName() const { return mFuture.empty() ? std::string() : mFuture.back().what; }

        [[nodiscard]] bool isSaved() const { return mSaved == mStep; }
        void noteSaved() { mSaved = mStep; }

    private:
        struct Step
        {
            engine::EffectDesign design; // As it is without it
            std::string what;
            int chosen = 0;
            int number = 0; // Of how it is without it
        };

        void put(Step& step);
        // A name that no other layer has
        std::string findFreeName(const std::string& name) const;

        engine::EffectDesign mDesign;
        std::vector<Step> mPast;
        std::vector<Step> mFuture;
        int mChosen = 0;
        int mVersion = 0;
        int mStep = 0; // Which of the ways it has been this is
        int mLast = 0;
        int mSaved = 0;
        unsigned int mGesture = 0;
    };
}
