#pragma once

#include <raylib.h>

#include "AirTables.h"
#include "engine/Atmosphere.h"
#include "engine/Fog.h"
#include "engine/Mesh.h"
#include "engine/Shader.h"

namespace engine
{
    // Draws an Atmosphere, for Sky. A small picture of it is worked out when the sun or the eye's height changes, so the
    // sky itself is quick to draw.
    class AirSky
    {
    public:
        AirSky() = default;
        ~AirSky();
        AirSky(const AirSky&) = delete;
        AirSky& operator=(const AirSky&) = delete;

        // Works the tables out again if the atmosphere isn't what they were made from, and says whether it did. Needs no window.
        [[nodiscard]] bool follow(const Atmosphere& atmosphere);
        // Outside of any drawing. The height is the eye's, in metres above the atmosphere's floor.
        void renderView(Vector3 sun, float height);
        void unload();

        // What else the sky shows
        struct Extras
        {
            Vector3 nightAbove{}; // Amounts of light that are there without a sun
            Vector3 nightLevel{};
            float stars = 0.0f;
            bool hasDisc = true;
            bool isUnbounded = false;
        };
        // After renderView()
        void draw(const Mesh& cube, Vector3 sun, Vector3 eye, const Fog& fog, const Extras& extras);
        Shader& getShader() { return mSkyShader; }
        [[nodiscard]] bool isReady() const { return mSheet.id != 0 && mView.id != 0; }

        // What's seen towards somewhere, leaving out the sun itself and the night's own light
        Vector3 look(Vector3 way, Vector3 sun, float height) const;
        // Sunlight that reaches a height, as an amount of light
        Vector3 getSunlight(float height, float sunUp) const;
        // How thick the air is at a height next to the ground, from 0 to 1
        float getShare(float height) const;
        // Colours far things as the air would, seen from a height
        ClearAir describeClearAir(Vector3 sun, float height) const;

    private:
        void uploadAir(Shader& shader, Vector3 sun, float height) const;
        [[nodiscard]] bool makePictures();

        Atmosphere mAtmosphere;
        AirTables mTables;
        Shader mTableShader;
        Shader mSkyShader;
        Texture2D mSheet{};
        RenderTexture2D mView{};
        Vector3 mViewSun{};
        float mViewHeight = 0.0f; // In kilometres, as the tables are
        bool mIsViewOld = true;
        bool mIsSheetOld = true;
        bool mHasFailed = false;
    };
}
