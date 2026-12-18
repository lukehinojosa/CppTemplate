#pragma once

#include <engine/Color.h>
#include <engine/Math.h>

#include "Look.h"
#include "Points.h"

namespace engine
{
    class Tilemap;
}

namespace creatures2d
{
    // A soft round lump that keeps its size: it squashes when it lands, bulges round what it presses on and can be split
    class Blob
    {
    public:
        Blob() = default;
        Blob(engine::Vector2 middle, float radius, int count = 18, float firmness = 0.6f);

        void update(const engine::Tilemap& map, const PhysicsSettings& settings, float dt);
        // Into two halves going apart that way, giving back the other half
        Blob split(engine::Vector2 way);
        void knock(engine::Vector2 speed, float dt);

        engine::Vector2 getMiddle() const;
        float getRadius() const { return mRadius; }
        Points& getPoints() { return mPoints; }
        const Points& getPoints() const { return mPoints; }
        void draw(engine::Color color, const Look& look) const;

    private:
        Points mPoints;
        float mRadius = 8.0f;
        float mFirmness = 0.6f;
    };

    // A sheet hanging from its top edge, such as a flag, a curtain or a web
    class Cloth
    {
    public:
        Cloth() = default;
        Cloth(engine::Vector2 topLeft, float width, float height, int across, int down);

        // Wind, in pixels a second each second
        void update(const engine::Tilemap& map, const PhysicsSettings& settings, engine::Vector2 wind, float dt);

        Points& getPoints() { return mPoints; }
        const Points& getPoints() const { return mPoints; }
        // Its back is seen where it folds over
        void draw(engine::Color front, engine::Color back) const;

    private:
        int getIndex(int x, int y) const { return y * mAcross + x; }

        Points mPoints;
        int mAcross = 2;
        int mDown = 2;
    };
}
