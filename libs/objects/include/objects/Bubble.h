#pragma once

#include <string>
#include <vector>

#include "People.h"

namespace objects
{
    // A few words in the air over something, on a Canvas that comes and goes. How it looks is up to the Theme.
    class Bubble
    {
    public:
        // Every frame while it's there. The hint is a line of its own, such as which key to press. Without any words it goes.
        void say(GameObject& over, const Reach& reach, const std::string& words, const std::string& hint);
        void hide(const World& world);
        // For good
        void remove(World& world);
        void keep(core::Snapshot& snapshot) { snapshot(mCanvas); }

        // As many lines as it takes for none to be longer than that, but for a single word
        static std::vector<std::string> split(const std::string& words, std::size_t longest);

    private:
        void make(World& world);
        void place(GameObject& over, const Reach& reach, std::size_t lines);

        Reference<GameObject> mCanvas;
    };
}
