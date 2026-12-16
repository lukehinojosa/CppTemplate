#pragma once

// How drawing mixes with what's already there. Each lasts until it's put back.
namespace engine
{
    enum class Blend
    {
        NONE, // For solid things: quicker where they hide each other, but see-through parts turn solid
        NORMAL,
        ADD, // For glows and fire: overlapping makes it brighter
        MULTIPLY, // For shade: overlapping makes it darker
        PREMULTIPLIED // For colours already multiplied by how solid they are, which can mix NORMAL and ADD
    };

    void setBlend(Blend blend);
    // Off draws over everything, however near it is
    void setDepthTest(bool isOn);
    // Off leaves nothing for later things to be hidden behind, which see-through ones want
    void setDepthWrite(bool isOn);
    // On also draws triangles seen from behind
    void setBothSides(bool isOn);
    // How near and how far can be seen, for views begun from now on
    void setViewDistance(double nearest, double furthest);
}
