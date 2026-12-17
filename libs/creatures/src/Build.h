#pragma once

#include <initializer_list>
#include <string>

#include "creatures/Design.h"

// Shorthand for putting animals together
namespace creatures::build
{
    struct Joint
    {
        engine::Vector3 place{};
        float radius = 0.0f;
    };

    LimbDesign makeLimb(const std::string& name, LimbKind kind, int spinePoint, std::initializer_list<Joint> joints);
    // Along the middle, so there's only one
    LimbDesign makeSingle(const std::string& name, LimbKind kind, int spinePoint, std::initializer_list<Joint> joints);
    LimbDesign makeLeg(const std::string& name, int spinePoint, engine::Vector2 foot, std::initializer_list<Joint> joints);

    // On both sides
    Detail makePair(DetailShape shape, const std::string& limb, engine::Vector3 place, engine::Vector3 size, engine::Color color, engine::Vector3 turn = {});
    Detail makeOne(DetailShape shape, const std::string& limb, engine::Vector3 place, engine::Vector3 size, engine::Color color, engine::Vector3 turn = {});

    Design makePerson();
    Design makeDog();
    Design makeCat();
    Design makeHorse();
    Design makeBird();
    Design makeLizard();
    Design makeSpider();
    Design makeAnt();
    Design makeCrab();
    Design makeCentipede();
    Design makeCentaur();
    Design makeOddity();
}
