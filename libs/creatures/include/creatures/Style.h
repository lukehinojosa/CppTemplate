#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace creatures
{
    // Speeds here are for the size of the legs, so a mouse and a giant can share them: 1 is about where walking stops being
    // possible, and people start to run at about 0.7.

    // One way of stepping, such as a trot
    struct Gait
    {
        std::string name = "walk";
        float from = 0.0f; // The speed it starts at
        // When each foot comes down, as a share of a whole step: how long after the one behind it, and after the one across
        // from it. Half a step for both is a trot, or an insect's three and three.
        float along = 0.25f;
        float across = 0.5f;
        bool isCrossed = false; // The sides swap over from one pair to the next, as in a cat's gallop

        float bob = 0.015f; // Up and down, as a share of how high the hips are
        float pitch = 0.0f; // Nose up and down, in degrees
        float flex = 0.0f; // The spine bending up and down, in degrees
        float lift = 0.1f; // How high the feet go, as a share of how high the hips are

        template<typename Visitor> void visit(Visitor& v)
        {
            v("name", name);
            v("from", from);
            v("along", along);
            v("across", across);
            v("crossed", isCrossed);
            v("bob", bob);
            v("pitch", pitch);
            v("flex", flex);
            v("lift", lift);
        }
    };

    // How a kind of animal moves. Those from getStyle() go by measurements of real ones where there are any, and everything
    // can be changed. Lengths of time are for the size of the legs too.
    struct Style
    {
        std::string name = "dog";
        std::vector<Gait> gaits; // From slow to fast
        int pairs = 2; // Of legs, which the walk was worked out for

        float swing = 1.1f; // How long a foot is in the air
        float ground = 0.46f; // The share of a step a foot spends on the ground, at a speed of 1
        float groundDrop = 0.2f; // How fast that shrinks with speed
        float leastGround = 0.18f;
        float mostGround = 0.8f;

        float sway = 0.01f; // Towards the feet that are down, as a share of how high the hips are
        float roll = 1.5f; // Degrees
        float twist = 2.0f; // Degrees the hips turn with each step
        float lean = 0.6f; // Into turns and when speeding up, where 1 is as far as balance asks
        float tilt = 0.9f; // How much of the ground's slope the body takes on
        float crouchSpring = 1.0f; // How quickly it gets up again from a landing

        float wave = 0.0f; // The spine bending from side to side, in degrees
        float waves = -0.5f; // How many fit along the body. Below 0 they run from the head to the tail.
        float bendiness = 0.6f; // How far the spine bends into a turn
        bool isLong = false; // The body follows its head round corners and over bumps, as a centipede's does

        float steadyHead = 0.7f; // How much of the body's movement the head doesn't follow
        float headBob = 0.0f; // A bird's head waiting and then catching up, as a share of how far it could
        float tailStiffness = 1.0f;

        bool isClinging = false; // Walks up walls and over edges
        bool isSideways = false; // Goes with its side first, as crabs do
        float steepest = 50.0f; // Ground it stands on, in degrees

        template<typename Visitor> void visit(Visitor& v)
        {
            v("name", name);
            v("gaits", gaits);
            v("pairs", pairs);
            v("swing", swing);
            v("ground", ground);
            v("ground_drop", groundDrop);
            v("least_ground", leastGround);
            v("most_ground", mostGround);
            v("sway", sway);
            v("roll", roll);
            v("twist", twist);
            v("lean", lean);
            v("tilt", tilt);
            v("crouch_spring", crouchSpring);
            v("wave", wave);
            v("waves", waves);
            v("bendiness", bendiness);
            v("long", isLong);
            v("steady_head", steadyHead);
            v("head_bob", headBob);
            v("tail_stiffness", tailStiffness);
            v("clinging", isClinging);
            v("sideways", isSideways);
            v("steepest", steepest);
        }

        // How long a foot is on the ground at a speed, as a share of the whole step
        float getGroundShare(float speed) const;
        // Which one suits a speed. It changes a little later than it has to, so it doesn't flicker between two.
        int findGait(float speed, int now) const;
    };

    // "person", "dog", "cat", "horse", "bird", "lizard", "spider", "ant", "crab" or "centipede". Any other name is a dog.
    const Style& getStyle(std::string_view name);
    std::vector<std::string> getStyleNames();
}
