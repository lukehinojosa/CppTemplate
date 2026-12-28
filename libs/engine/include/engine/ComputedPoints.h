#pragma once

#include <array>
#include <memory>
#include <string>

#include "ComputeBuffer.h"
#include "Fog.h"
#include "SceneShader.h"
#include "Texture.h"
#include "View.h"

namespace engine
{
    class CardSprites;
    struct CardTools;

    // Points that a SceneShader moves about, each drawn as a picture that faces the eye. They stay with the graphics card, so
    // there can be hundreds of thousands.
    class ComputedPoints
    {
    public:
        struct Look
        {
            std::string picture = "glow"; // One of listUsualPictures()
            bool isGlowing = true; // Brightens what's behind them, like light, rather than covering it
        };

        ComputedPoints();
        ~ComputedPoints();
        ComputedPoints(const ComputedPoints&) = delete;
        ComputedPoints& operator=(const ComputedPoints&) = delete;

        static int getMost();

        // Has them all start again next time
        void clear();
        // The first one has each of them start, and those after it move
        void step(ComputeShader& shader, int count, const SceneStep& step);
        [[nodiscard]] bool isEmpty() const { return mSteps == 0; }

        // Once a frame before anything is drawn, which phones need as drawing would have to wait for it otherwise
        void prepare(const View& view, const Matrix& place, const Look& look, const Fog& fog, Vector3 sunDirection);
        // After everything solid
        void draw(const View& view, const Matrix& place, const Look& look, const Fog& fog, Vector3 sunDirection);

    private:
        [[nodiscard]] bool fit(int count);
        void arrange(const View& view, const Matrix& place, const Look& look, const Fog& fog, Vector3 sunDirection);

        std::shared_ptr<CardTools> mpTools;
        std::unique_ptr<CardSprites> mpSprites;
        std::array<ComputeBuffer, 2> mPoints; // As they are, and as they were
        Texture mPictures;
        float mTime = 0.0f;
        int mCount = 0;
        int mSteps = 0;
        bool mIsArranged = false;
    };
}
