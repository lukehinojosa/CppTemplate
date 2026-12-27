#pragma once

#include <string>
#include <string_view>
#include <vector>

#include <engine/Clouds.h>

#include "Component.h"

namespace objects
{
    // Clouds for the Sky, which drift with the Wind, change by themselves and shade the ground. Places can be painted cloudier
    // or clearer with the World Painter, and stay so while clouds drift through.
    class Clouds : public Component
    {
    public:
        static constexpr const char* TYPE = "Clouds";
        static constexpr const char* HELP = "Clouds in the sky, which can be painted";
        static constexpr float FURTHEST = 60000.0f; // Metres, for what's painted

        enum class Weather
        {
            CLEAR,
            FAIR,
            CLOUDY,
            GREY,
            STORMY
        };
        enum class High
        {
            NONE,
            WISPS,
            VEIL,
            ROLLS
        };

        Weather weather = Weather::FAIR;
        High high = High::WISPS;
        float amount = 1.0f; // Next to how many the weather has
        int seed = 1;

        static const std::vector<std::string_view>& getWeatherNames();

        // Places in the world, in metres
        const std::vector<engine::CloudPatch>& getPainted() const { return mClouds.painted; }
        void setPainted(std::vector<engine::CloudPatch> painted);
        // As a scene file has them
        static core::Data writePainted(std::vector<engine::CloudPatch> painted);
        // For a Sky, with whatever it takes to show them
        engine::Clouds& prepare();

        void visit(Properties& values) override;
        void onKeep(core::Snapshot& snapshot) override;
        void onChanged() override;
        void onUpdate(float dt) override;

    private:
        // What the weather is made of
        void suit();
        static std::vector<engine::CloudPatch> readPainted(const core::Data& data);
        static std::string findProblem(const core::Data& data);

        engine::Clouds mClouds;
        std::string mKept; // What's written of what's painted, for rewinding
        bool mIsKeptOld = true;
        bool mIsSuited = false;
        int mSeedUsed = 0;
    };
}
