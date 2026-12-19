#pragma once

#include <algorithm>
#include <array>
#include <span>
#include <vector>

#include "Heard.h"
#include "Picture.h"

namespace acoustics
{
    // Turns pictures of what rays found into what there is to hear, blending each with the ones before
    class EchoReader
    {
    public:
        // Seconds to blend over. Few rays make the echo waver from one picture to the next, and 0 shows how much.
        float smoothing = 0.4f;

        void read(const Picture& picture, float dt);
        // The straight way, which needs the scene
        void findStraightWays(const Scene& scene, const Request& request);
        void forget();
        // Makes room for as many rays as there may be, so that more of them later never allocates
        void makeRoom(int rays) { mWays.reserve((std::size_t)std::max(rays, 0)); }

        std::span<const Heard> getHeard() const { return mHeard; }
        const Heard* find(unsigned int id) const;
        const Room& getRoom() const { return mRoom; }

    private:
        struct Late
        {
            Bands energy{};
            Around around{};
            float shortest = -1.0f; // Below 0 for none
        };

        Heard& claim(const Source& source, const Request& request);
        void readRoom(const Picture& picture, float share);
        void findWays(const Request& request);
        [[nodiscard]] static float findShortest(const Picture& picture, int source, int bounce);
        void addBounce(const Picture& picture, int source, int bounce, Bands& sum, Late& late) const;
        Late readLate(const Picture& picture, int source) const;
        static void keepMirrors(Heard& heard, std::span<const Mirror> found, unsigned int& nextId);
        // Adds what there were too many of to play one by one to the rest
        void readMirrors(const Picture& picture, int source, Heard& heard, float dt, Late& late);
        void addToGraph(const Picture& picture);

        std::array<Heard, MOST_SOURCES> mHeard{};
        std::vector<Around> mWays; // Each ray's
        Room mRoom;
        Bands mFade{}; // How much of the energy a metre takes
        Bands mKept = { 0.5f, 0.5f, 0.5f }; // And how much each bounce leaves
        unsigned int mNextMirror = 1;
        bool mHasRoom = false;
    };
}
