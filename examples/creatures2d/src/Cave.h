#pragma once

#include <engine/Math.h>
#include <engine/Tilemap.h>

// The cave the creatures live in, laid out in letters: floors, slopes, steps, a pit, a low tunnel, a pillar with a pole up
// it, an overhang to cling under, platforms, a bar to hang from, and a gallery up high
class Cave
{
public:
    static constexpr int TILE = 16;

    Cave();

    const engine::Tilemap& getMap() const { return mMap; }
    // Where the ground is under a place, looking down from it
    engine::Vector2 findGround(engine::Vector2 above) const;
    // Only what's in sight
    void draw(engine::Rectangle seen) const;

private:
    void drawCell(int x, int y) const;

    engine::Tilemap mMap;
};
