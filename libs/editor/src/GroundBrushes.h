#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

#include <engine/PaintedGround.h>

namespace editor
{
    // A round place on ground, counted in its squares from its middle
    struct GroundBrush
    {
        engine::Vector2 at{};
        float radius = 4.0f;
        float soft = 0.7f; // How much of that fades out, from 0 to 1
        std::optional<engine::Vector2> to{}; // Where it goes from there, for all of a line at once

        // From 1 in the middle to 0 at the edge
        float getShare(engine::GroundPoint point) const;
        engine::GroundArea getArea() const;
    };

    // What a brush does to ground
    struct GroundAct
    {
        enum class Kind
        {
            RAISE, // By metres, which can be less than 0
            ROUGHEN, // The same, but for bumps that belong to the place
            FLATTEN, // To a height
            PAINT, // With a surface
            GROW, // Grass, to a length
            SOAK // How it takes water in
        };

        Kind kind = Kind::RAISE;
        float height = 0.0f;
        engine::GroundSurface surface = engine::GroundSurface::SOIL;
        int grass = 0; // Centimetres
        engine::PaintedGround::Soaking soaking{};
    };

    // One go of a brush over ground, for as long as it's pressed. What it adds up to only depends on where it has been, so
    // nothing is lost by going slowly.
    class GroundStroke
    {
    public:
        explicit GroundStroke(const engine::PaintedGround& before);

        // Metres for raising and roughening. For flattening it nears what's wanted without ever passing it: 1 is most of the
        // way. Paint and grass get that share of the way however often it goes over them, so their edges stay soft.
        void add(engine::PaintedGround& ground, const GroundBrush& brush, const GroundAct& act, float amount);
        // How much of that is a share of the way
        static float findAmount(float share);
        // As it was, for whatever was changed
        void putBack(engine::PaintedGround& ground) const;
        const engine::PaintedGround& getBefore() const { return mBefore; }

    private:
        engine::PaintedGround mBefore;
        std::vector<float> mAmounts; // Row by row
        engine::GroundArea mTouched = engine::GroundArea::nothing();
    };

    // Takes the edge off what's under it
    void smoothGround(engine::PaintedGround& ground, const GroundBrush& brush, float share);
    // A straight way up or down from one place to another, as wide as the brush. Gives where that is.
    engine::GroundArea rampGround(engine::PaintedGround& ground, const GroundBrush& from, engine::Vector2 to);
    // Paints wherever it's steeper than that, with points this many metres apart
    void paintSteep(engine::PaintedGround& ground, float apart, float degrees, engine::GroundSurface surface);

    // What new ground can be
    enum class GroundStart
    {
        FLAT,
        HILLS,
        VALLEY,
        ISLAND,
        MOUNTAINS,
        BEACH
    };
    constexpr std::array<std::string_view, 6> GROUND_STARTS = { "flat", "hills", "valley", "island", "mountains", "beach" };
    engine::PaintedGround makeGround(GroundStart start, int across, float apart, std::uint32_t seed = 1);
}
