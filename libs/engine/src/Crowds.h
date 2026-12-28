#pragma once

#include <memory>
#include <string>
#include <vector>

#include "CardSprites.h"
#include "engine/EffectDesign.h"
#include "engine/Fog.h"
#include "engine/View.h"

namespace engine
{
    class Wind;

    // What particles of one layer look like, apart from what's in its settings
    struct CrowdPicture
    {
        struct Frame
        {
            Rectangle part{}; // Of the texture, from 0 to 1
            Vector2 shape = { 1.0f, 1.0f }; // How wide and high it is next to the longer of those
            float end = 0.0f; // Seconds from the start until the next one
        };
        TextureHandle texture{};
        std::vector<Frame> frames;
        float seconds = 0.0f;
        ParticleFrames kind = ParticleFrames::ANY;
    };

    // One layer of an effect that goes on, a step at a time
    struct CrowdStep
    {
        unsigned int source = 0;
        const ParticleSettings* pSettings = nullptr;
        Vector3 from{};
        Vector3 to{};
        Quaternion turn = identity();
        float scale = 1.0f;
        float floor = 0.0f;
        float seed = 0.0f;
        int bursts = 0; // New ones, all at once
        int steady = 0; // And spread over the way it went
    };

    // How they're lit
    struct CrowdLight
    {
        Color surroundings = WHITE;
        Fog fog{};
        Vector3 sunDirection = { 0.0f, 1.0f, 0.0f };
    };

    // Layers of effects with so many particles that the graphics card moves, sorts and draws them by itself. They do the same
    // as the others. The processor only says how many to start and where. Only for Effects, and not where there are no
    // compute shaders.
    class Crowds
    {
    public:
        static constexpr float FROM = 1000.0f; // With this many at once, a layer is one of these

        // How many a layer has at once, at most
        static float countAtOnce(const ParticleSettings& settings);
        // The most the graphics card is given of any layer
        static float getMost();

        [[nodiscard]] bool load();
        void unload();
        void clear();
        [[nodiscard]] bool isLoaded() const { return mpTools != nullptr; }
        // Those with settings in this list, which are about to go away
        void forget(const ParticleSettings* pFirst, std::size_t count);
        // Their looks may have changed
        void refresh();

        // Between steps, for every layer of an effect that's one of these. The new ones are there after the next step.
        void feed(const CrowdStep& step);
        [[nodiscard]] bool needsPicture(const CrowdStep& step) const;
        void setPicture(const CrowdStep& step, const CrowdPicture& picture);
        // All of them, or only one effect's
        void step(float dt, float time, const Wind* pWind, unsigned int source = 0);
        void moveOrigin(Vector3 by);

        // With its blending and so on already set
        void draw(const View& view, const CrowdLight& light, float reach);
        [[nodiscard]] bool isEmpty() const { return mCrowds.empty(); }
        // Roughly, as only the graphics card knows
        std::size_t countParticles() const;

    private:
        struct Crowd
        {
            CrowdStep last;
            ComputeBuffer particles;
            ComputeBuffer looks;
            CardSprites sprites;
            CrowdPicture picture;
            Vector3 moved{}; // Since the last step
            float raised = 0.0f;
            unsigned int next = 0; // Where the next new one goes
            unsigned int born = 0;
            float left = 0.0f; // Seconds until the last of them is over
            bool isFresh = true;
            bool isCarried = false; // Along with its effect, since the last step
            bool isPictured = false;
            bool isArranged = false;
        };

        Crowd* find(const CrowdStep& step) const;
        [[nodiscard]] bool fit(Crowd& crowd) const;
        void writeLooks(Crowd& crowd) const;
        void move(Crowd& crowd, float dt, float time, const Wind* pWind);
        void arrange(Crowd& crowd, const View& view, const CrowdLight& light, float reach);
        void show(Crowd& crowd, const View& view, const CrowdLight& light);

        std::shared_ptr<CardTools> mpTools;
        std::vector<std::unique_ptr<Crowd>> mCrowds;
        // The last view, which phones sort them for ahead of the next one
        View mView;
        CrowdLight mLight;
        float mReach = 0.0f;
        bool mHasView = false;
    };
}
