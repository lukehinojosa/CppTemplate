#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

#include "BakedLight.h"
#include "Blockers.h"
#include "Capsules.h"
#include "Color.h"
#include "Fog.h"
#include "Cascades.h"
#include "FrameCosts.h"
#include "Frustum.h"
#include "Light.h"
#include "LightShadows.h"
#include "Math.h"
#include "Mist.h"
#include "Nooks.h"
#include "Paths.h"
#include "Rays.h"
#include "Reflections.h"
#include "Shader.h"
#include "TextureHandle.h"
#include "View.h"
#include "VirtualShadows.h"

namespace engine
{
    // The light that comes from all around rather than from a lamp, as amounts. Sky::getSurroundings() gives the sky's.
    struct Surroundings
    {
        Vector3 above = { 0.30f, 0.36f, 0.45f };
        Vector3 level = { 0.36f, 0.38f, 0.40f }; // At the horizon
        Vector3 below = { 0.14f, 0.13f, 0.12f }; // Thrown back up by the ground
        std::optional<LightCube> sides = std::nullopt; // How much arrives from each side, where it isn't the same all the way round
    };

    class Changes;
    class ComputeShader;
    class LightPatches;
    class PatchScreen;
    class Wind;

    // How clouds shade the ground, which Sky::light() works out when it has some
    struct CloudShade
    {
        TextureHandle picture{};
        Vector4 place{}; // What lit_surface.hlsli is told
        Vector4 look{};
        float atEye = 1.0f; // How much sunlight gets through where the eye is
    };

    // What water does to the light on things under it, which Water works out
    struct WaterShade
    {
        TextureHandle light{}; // How high it is and how large waves gather light
        TextureHandle pattern{}; // How small ones do
        Vector4 place{}; // What water_light_values.hlsli has
        Vector3 takes{}; // How much of each colour a metre of it takes
        float strength = 1.0f; // Of the pattern, from 0 for none

        [[nodiscard]] bool isAny() const { return light.id != 0 && pattern.id != 0 && place.z > 0.0f; }
    };

    // What light does on blades of Grass besides falling on them from the sun, the sky and lamps. Each can be on by itself
    // anywhere, and takes a little longer to draw.
    struct GrassLight
    {
        bool hasShine = false; // Glints from the sun and lamps, and reflections of the sky
        bool hasSoftShadows = false; // Softer edges to the sun's
        bool hasLampShadows = false; // From lamps that cast them
        bool hasNooks = false; // Darker where they meet things, from Lighting::renderNooks()

        [[nodiscard]] bool isAny() const { return hasShine || hasSoftShadows || hasLampShadows || hasNooks; }
    };

    // One part of what surfaces are like or how they're shaded, to look for mistakes. Shadows have a colour for how fine they
    // are, from blue to red, and a shade for each page they're cut into.
    enum class SurfaceView
    {
        LIT, // As usual
        NORMALS, // Which way they face, bumps and all: red is towards +x, green up and blue towards +z
        COLORS,
        ROUGHNESS,
        METALNESS,
        SUN_SHADOWS,
        LAMP_SHADOWS, // Of the lamp that shines on it the most
        PATCHES, // That light thrown from one thing onto another is kept in, see renderRays(). Smaller ones are bluer.
        BOUNCED_LIGHT // That light alone, as if everything were white
    };

    // Lights surfaces the way real ones behave, from a sun with a shadow map, the surroundings, and up to MOST_LIGHTS
    // others that can cast shadows too. Each frame: renderShadows(...) in onRenderOffscreen() with a function that draws
    // everything solid. Then in onDraw3D(), apply(getView()) before anything lit.
    class Lighting
    {
    public:
        static constexpr int MOST_LIGHTS = 32; // At once. With more, the ones that matter least from where the eye is are left out.

        Lighting();
        ~Lighting();
        Lighting(const Lighting&) = delete;
        Lighting& operator=(const Lighting&) = delete;

        SunLight sun;
        std::vector<Light> lights;
        Surroundings surroundings;
        float ambient = 1.0f; // Multiplies the light from the surroundings, or the baked light
        int viewer = 0; // Which of the windows that take turns showing one world this is for, below Clouds::MOST_VIEWERS
        // Used in place of the surroundings when there is some. Level::setUpLights() sets it, and the level has to outlive it.
        const BakedLight* pBakedLight = nullptr;
        CloudShade cloudShade;
        WaterShade waterShade; // Only for light that isn't plain
        Fog fog; // None until it has a visibility
        // The water the eye is in, for what's drawn after everything else, such as Effects. Only when it isn't in fog already.
        std::optional<Fog> eyeFog = std::nullopt;
        bool isEyeNearWater = false; // So that what's in it needs to be known sharply
        Mist mist; // Has the sun and lamps shine through that fog, with renderMist()
        // Characters as rounded sticks, which darken what's near them by the light from all around they block, and shade
        // it from lamps without shadow maps and from the sun past its map. Fill each frame, such as with Capsules::add().
        Capsules capsules;
        // Hills, walls and other big solid things, for skipping what's behind them. Fill it once with what's drawn and never
        // moves, such as with Terrain::addTo() and Level::addTo(), and clear it when that goes.
        Blockers blockers;
        const Wind* pWind = nullptr; // Bends copies with Surface::sway, when there is one. It has to outlive this.
        float exposure = 1.0f; // Multiplies all light, as a camera does in the dark
        int lightsAtOnce = MOST_LIGHTS; // Fewer are quicker, such as Quality::lightsAtOnce
        WaterDetail water = WaterDetail::FULL; // How finely water that flows is worked out, such as Quality::water
        bool shadowsEnabled = true;
        float shadowSharpness = 1.0f; // How crisp the sun's are up close, from 0 for soft to 1
        float shadowExtent = 40.0f; // Half-width of the square area the sun's shadow map covers, centered on the focus point
        // Further than that, shadows go on in wider and coarser squares until this far away, with as many squares as
        // shadowCascades in all. Focus on the eye with these. It costs about as much again for each square.
        float shadowReach = 0.0f;
        int shadowCascades = Cascades::MOST; // Such as Quality::shadowCascades. Plain light has two at most.
        // Follows rays through the sun's map to its disc at each shadow's edge, so shadows are sharp where things touch
        // and soften further away as real ones do, the softer the bigger the sun. Off gives crisp edges, as plain light
        // always has. Such as Quality::softShadows.
        bool softShadows = true;
        GrassLight grassLight;
        SurfaceView shown = SurfaceView::LIT; // In place of the light on everything lit. Its shaders are loaded once it's needed.

        RayParts rays; // See renderRays()

        // How many pages the sun's and the other lights' shadows can be cut into, such as Quality::shadowPages, for shadows as
        // fine as the screen from right in front of the eye to shadowReach (or shadowExtent, if that's further). Each takes
        // 80 KB. With 0, with plain light, or without our own Vulkan renderer, they're drawn in squares as above. It takes
        // renderShadows() with a view, and only meshes, models, copies and terrain can cast them.
        int shadowPages = 0;

        // shadowMapSize is in texels; 0 disables the sun's shadows entirely (no depth framebuffer is made)
        [[nodiscard]] bool init(int shadowMapSize = 2048);
        void unload();

        // Changes how sharp shadows are, such as to Quality::shadowMapSize. Does nothing when it's that already, so it
        // can be called every frame, outside renderShadows().
        void setShadowMapSize(int size);
        // The same for all the other lights together, such as Quality::lightShadowMapSize. They have none until it's set.
        void setLightShadowMapSize(int size);

        // Lights everything more simply, such as for Quality::hasPlainLight. It's several times as quick, with no
        // shadows but the sun's, and simpler reflections, panels and tubes. Nothing follows rays with it.
        void setPlain(bool isPlain);
        [[nodiscard]] bool isPlain() const { return mIsPlain; }
        // Has a shader of your own, with lit_surface.hlsli in it, light things as the others do for a view. Between that view's
        // apply() and the next.
        void tellAll(Shader& shader, const View& view) const;

        // For a Material, or beginShader for the shapes in Draw3D.h. Ask for these each time, as inside renderShadows()
        // they give simpler shaders that only draw what a shadow needs.
        const Shader& getShader() const { return getShaders().plain; }

        // For InstancedMesh, with the same lights and shadows
        const Shader& getInstancedShader() const { return getShaders().instanced; }

        // For an animated Model, with the same lights and shadows
        const Shader& getAnimatedShader() const { return getShaders().animated; }

        // For Grass. It isn't loaded while shadows are made, as grass casts none, or before allowGrass().
        const Shader& getGrassShader() const
        {
            const Shaders& shaders = getShaders();
            if (mHasRays && shaders.rayedGrass.isLoaded())
            {
                return shaders.rayedGrass;
            }
            return (grassLight.isAny() || !mIsPlain) && shaders.choiceGrass.isLoaded() ? shaders.choiceGrass : shaders.grass;
        }
        // The same with parts cut out by its picture, such as tufts. It takes a while to load, so it's only loaded once this has
        // asked for it, at the next apply().
        const Shader& getCutGrassShader() const
        {
            mWantsCutGrass = true;
            return getShaders().cutGrass;
        }
        // Before drawing any Grass, which asks for it by itself when it's loaded
        void allowGrass() { mAllowsGrass = true; }
        // Before drawing any Surface::raised, as its shaders take a moment to load. Without it they're drawn flat.
        void allowRaised() { mAllowsRaised = true; }
        // The same before drawing any Surface::pPainted. Without it, only the mesh's own colors are seen.
        void allowPainted() { mAllowsPainted = true; }

        // Inside renderShadows(), where only what can cast a shadow needs drawing
        [[nodiscard]] bool isCasting() const { return mIsCasting; }
        // The same, for the sun's alone
        [[nodiscard]] bool isSunCasting() const { return mIsCasting && mIsSun; }
        // While that's into one small page after another
        [[nodiscard]] bool isCastingInPages() const { return mIsCasting && mHasPages && !mIsMarking; }
        // Inside renderReflections(), where what shouldn't see itself can be left out
        [[nodiscard]] bool isReflecting() const { return mIsReflecting; }
        // While only a part of what surfaces are like is drawn, where a sky or anything else that isn't one is best left out
        [[nodiscard]] bool isShowingPart() const { return shown != SurfaceView::LIT && !mIsReflecting && mShownShaders.areLoaded(); }
        // Whether fog hides all of a ball from the eye that was last applied, for skipping what's in it. Never while casting,
        // as shadows can fall outside the fog. Leave what shines through.
        [[nodiscard]] bool isLostInFog(Vector3 center, float radius) const { return !mIsCasting && getThinnestFog().hides(mEye, center, radius); }
        // The same, or behind the blockers. Levels, terrain, grass and copies skip theirs by themselves.
        [[nodiscard]] bool isHidden(Vector3 center, float radius) const { return isLostInFog(center, radius) || (!mIsCasting && blockers.hides(center, radius)); }
        // The same for a box, which the matrix places in the world. It fits most things closer, so more are skipped.
        [[nodiscard]] bool isHidden(const Box& box, const Matrix& place) const;
        // What the light being drawn for can see, for skipping the rest
        const Frustum& getCasterFrustum() const { return mCasterFrustum; }

        // drawCasters is called for each picture that the lights need; it should draw everything that casts shadows
        template<class DrawFn>
        void renderShadows(Vector3 focus, DrawFn drawCasters)
        {
            const CostPart part("Shadows");
            if (beginShadowPass(focus))
            {
                for (int i = 0; i < mCascades.getCount(); i++)
                {
                    beginCascade(i);
                    drawCasters();
                    endCascade();
                }
                endShadowPass();
            }
            renderLightShadows(focus, drawCasters);
        }

        // The same for a view such as Game::getMainView(), or Headset::getWideView() for both eyes, which shadowPages needs.
        // Whatever isn't in pages is focused on the spot.
        template<class DrawFn>
        void renderShadows(const View& view, Vector3 focus, DrawFn drawCasters)
        {
            if (!beginPages())
            {
                renderShadows(focus, drawCasters);
                return;
            }
            const CostPart part("Shadows");
            drawCasters();
            endPages(view, focus);
            renderLightShadows(focus, drawCasters);
        }
        // For showing how it's doing
        const VirtualShadows& getVirtualShadows() const { return mVirtual; }

        // Works out the mist in front of a view such as Game::getMainView(), or Headset::getWideView() for both eyes. Call it
        // once a frame after renderShadows(). It costs nothing without any fog or banks, and other views have even fog.
        void renderMist(const View& view);

        // Darkens corners, with drawSolids as in renderShadows() and a view such as Game::getMainView(). It's skipped when
        // that view has no size, so it can be called with an empty one to turn it off.
        template<class DrawFn>
        void renderNooks(const View& view, DrawFn drawSolids)
        {
            const CostPart part("Nooks");
            if (beginNooks(view))
            {
                drawSolids();
                endNooks();
            }
        }
        // Draws only which pixels things cover, into a view whose target keeps how far off they are, such as Outline's. What has
        // the lighting's own shaders is drawn with plainer ones, as for shadows.
        template<class DrawFn>
        void renderShapes(const View& view, DrawFn drawShapes)
        {
            beginShapes(view);
            drawShapes();
            endShapes(view);
        }

        Nooks& getNooks() { return mNooks; }
        const Nooks& getNooks() const { return mNooks; }

        // Pictures each room for shiny things to reflect. It's a lot of drawing, so do it once everything is in place, and
        // again only when that has changed a lot. drawAll gets a view to draw everything in, sky included, starting with
        // apply(). Set a size first, such as Quality::reflectionSize, as without one there are none.
        template<class DrawFn>
        void renderReflections(std::span<const Room> rooms, DrawFn drawAll)
        {
            const CostPart part("Reflections");
            // Twice, so that shiny things show up in each other
            for (int pass = 0; pass < 2; pass++)
            {
                const std::size_t pictures = mReflections.start(rooms);
                for (std::size_t i = 0; i < pictures; i++)
                {
                    const View& view = beginReflection(i);
                    drawAll(view);
                    endReflection(i);
                }
            }
        }
        void setReflectionSize(int size) { mReflections.setSize(size); }

        // Pictures the sky for shiny things outdoors to reflect, which Sky::light() does for you. Call it every frame and before
        // renderReflections(). drawSky gets a view as drawAll does, whenever the sky has changed or there's no picture yet.
        template<class DrawFn>
        void renderSky(bool hasChanged, DrawFn drawSky)
        {
            const CostPart part("Reflected sky");
            const std::size_t pictures = mIsPlain ? 0 : mReflections.startSky(hasChanged);
            for (std::size_t i = 0; i < pictures; i++)
            {
                drawSky(mReflections.beginSkyPicture(i));
                mReflections.endSkyPicture(i);
            }
            blurSky();
        }

        // Whether this computer can follow rays. It takes a graphics card made for it, and our own Vulkan renderer.
        [[nodiscard]] static bool canFollowRays();

        // Follows rays of light for whatever is on in rays, with drawSolids and a view as in renderNooks(). Call it after
        // renderShadows() and before renderReflections(). It does nothing with none on, or where rays can't be followed.
        // Things out of sight can still be met, so skip only what getCasterFrustum() can't see.
        // Game::getDrawnViews() gives the views: one for a window, or one for each of a headset's eyes, which then share what
        // rays find wherever they see the same spot.
        template<class DrawFn>
        void renderRays(const ViewList& views, DrawFn drawSolids)
        {
            std::for_each(views.begin(), views.end(), [this](const View& view) { askForGuides(view); });
            if (!wantsRays())
            {
                mRays.rest();
                return;
            }
            const CostPart part("Rays");
            if (!beginGathering())
            {
                return;
            }
            drawSolids();
            endGathering();
            mRays.forget();
            beginPatches(views);
            for (std::size_t i = 0; i < views.size() && i < Rays::MOST_EYES; i++)
            {
                if (beginRays(views[i], i))
                {
                    drawSolids();
                    endRays(views[i]);
                }
            }
        }

        // Adds to a picture of how light really travels, which drawPaths() then shows in place of what's solid. It starts
        // again whenever something moves.
        template<class DrawFn>
        void renderPaths(const View& view, DrawFn drawSolids)
        {
            if (beginGathering())
            {
                drawSolids();
                endGathering();
                addPaths(view);
            }
        }
        // In onDraw3D(), over the sky. Draw as usual while there's none for this view.
        [[nodiscard]] bool hasPaths(const View& view) const { return mPaths.areFor(view); }
        void drawPaths(const View& view);
        // How many times each spot has been followed back from, out of Paths::MOST_FRAMES. It's fairly smooth by 500.
        [[nodiscard]] int getPathFrames() const { return mPaths.getFrames(); }

        // Uploads lights, where the eye is, and the shadow maps; call before drawing lit models
        void apply(const View& view);

        // Before drawing something that moves, gives it the baked light of where it is, rather than of where the eye is.
        // Does nothing when there's none. The other one puts it back for whatever is drawn next.
        void lightFor(const Shader& shader, Vector3 place) const;
        void lightForRest(const Shader& shader) const;

        // See Game::onOriginMoved(). The lights in it and its fog's floor are the game's to move, and so is its baked light.
        void moveOrigin(Vector3 by);
        // Where the eye was at the last apply()
        Vector3 getEye() const { return mEye; }
        // How many pixels across something a metre wide is, a metre in front of the eye, at the last apply()
        float getPixelsPerMetre() const { return mPixelsPerMetre; }

        // Uploads the same lights and eye position to another shader that names its uniforms as lit.frag does,
        // for materials of its own; shadows stay with the built-in shader
        void uploadTo(Shader& shader, const View& view) const;
        // The same for a compute shader with light_values.hlsli in it
        void uploadTo(ComputeShader& shader, const View& view) const;

    private:
        template<class DrawFn>
        void renderLightShadows(Vector3 focus, DrawFn drawCasters)
        {
            if (mHasPages)
            {
                mHasLightShadows = false; // They're in there too
                return;
            }
            mLightShadows.setSize(mLightShadowSize);
            const std::size_t pictures = hasShadowMaps() ? mLightShadows.start(lights, focus) : 0;
            for (std::size_t i = 0; i < pictures; i++)
            {
                beginLightShadow(i);
                drawCasters();
                endLightShadow();
            }
            mHasLightShadows = pictures > 0;
        }

        // For what's drawn as it is, as many copies, and with bones
        struct Shaders
        {
            Shader plain;
            Shader instanced;
            Shader animated;
            Shader grass; // Only where things are lit, and once there's some
            Shader cutGrass; // As grass, once something asks for it
            Shader raised; // As grass, once something needs it
            Shader choiceGrass; // In place of grass, for what grassLight has on
            Shader rayedGrass; // In place of grass while rays are followed
            Shader painted; // As raised

            [[nodiscard]] bool areLoaded() const { return plain.isLoaded() && instanced.isLoaded() && animated.isLoaded(); }
        };

        struct PlainShaders
        {
            Shaders solid;
            Shaders holed; // For what has holes in its picture
        };

        const Shaders& getShaders() const { return mIsMarking ? mMarkShaders : mIsFacing ? mSolidShaders : mIsCasting ? mCasterShaders : isShowingPart() ? mShownShaders : mIsPlain ? mPlainShaders[mPlainInUse].solid : mLitShaders; }
        [[nodiscard]] bool beginShadowPass(Vector3 focus);
        void beginCascade(int which);
        void endCascade();
        void endShadowPass();
        [[nodiscard]] bool beginPages();
        void endPages(const View& view, Vector3 focus);
        void markPages(const View& view);
        [[nodiscard]] bool hasSunShadows() const;
        [[nodiscard]] bool loadMarks();
        void loadShown();
        [[nodiscard]] bool beginNooks(const View& view);
        void beginShapes(const View& view);
        void endShapes(const View& view);
        void endNooks();
        const View& beginReflection(std::size_t picture);
        void endReflection(std::size_t picture);
        void blurSky();
        void beginLightShadow(std::size_t picture);
        void endLightShadow();
        static void setSlots(Shader& shader);
        static void setSlots(Shaders& shaders);
        void choosePlain(const View& view);
        void loadRaised(Shaders& shaders, const char* pFragment) const;
        void loadPainted(Shaders& shaders, const char* pFragment) const;
        void loadGrass(Shaders& shaders, const char* pSolid, const char* pCut) const;
        void loadRayedGrass();
        [[nodiscard]] static bool loadPlain(PlainShaders& made, const char* pSolid, const char* pHoled);
        void uploadAll(Shader& shader, const View& view) const;
        void applyTo(Shaders& shaders, const View& view) const;
        void createShadowMap(int size, int count);
        void unloadShadowMap();
        [[nodiscard]] bool isShowingPatches() const { return shown == SurfaceView::PATCHES || shown == SurfaceView::BOUNCED_LIGHT; }
        [[nodiscard]] bool wantsPatches() const { return !mIsPlain && (getBounces() != Bounces::NONE || isShowingPatches()); }
        [[nodiscard]] Bounces getBounces() const { return rays.pickBounces(hasBakedLight()); }
        [[nodiscard]] bool wantsRays() const { return rays.hasShadows || rays.hasReflections || wantsPatches(); }
        void beginPatches(const ViewList& views); // Once a frame, before any eye
        void renderPatches(const View& view);
        void uploadPatches(Shader& shader) const;
        [[nodiscard]] bool hasRayShadows() const { return rays.hasShadows && shadowsEnabled && mHasRays; }
        // Mist and water need the maps even so
        [[nodiscard]] bool hasShadowMaps() const { return shadowsEnabled && (!hasRayShadows() || mist.isWanted(fog) || waterShade.isAny()); }
        // Through the gaps in mist things can be seen from further off
        [[nodiscard]] Fog getThinnestFog() const;
        [[nodiscard]] bool beginGathering();
        void endGathering();
        [[nodiscard]] bool beginRays(const View& view, std::size_t eye);
        void endRays(const View& view);
        void addPaths(const View& view);
        // Which of the lights that are picked get their shadows from rays that are smoothed, by what's most important
        void pickSources(Vector3 eye);
        void askForGuides(const View& view) const;
        template<typename AnyShader> void tell(AnyShader& shader, const View& view) const;
        template<typename AnyShader> void uploadRays(AnyShader& shader, bool areRaw) const;
        enum class ShadowsFrom
        {
            RAYS, // Where they're followed
            MAPS
        };
        template<typename AnyShader> void uploadLights(AnyShader& shader, Vector3 eye, ShadowsFrom from = ShadowsFrom::RAYS) const;
        template<typename AnyShader> void uploadSurroundings(AnyShader& shader) const;
        void uploadWind(Shader& shader) const;
        [[nodiscard]] bool hasBakedLight() const { return pBakedLight != nullptr && pBakedLight->isLoaded(); }
        // The shadows, which only our own shaders have
        void uploadShadows(Shader& shader) const;
        void bindShadows() const;

        Shaders mLitShaders;
        std::array<PlainShaders, 8> mPlainShaders; // In place of those, once it's plain, by whether they show mist, reflect rooms and have capsules
        std::size_t mPlainInUse = 0;
        Shaders mSolidShaders; // For rays, which need to know how things face as well. Only where they can be followed.
        Shader mHoledSolid;
        Shaders mShownShaders; // For what isn't light, see shown
        Shaders mMarkShaders; // For finding which pages of the sun's shadow map show
        Shader mHoledMark;
        Shader mLampMark;
        bool mAllowsRaised = false;
        bool mAllowsPainted = false;
        bool mAllowsGrass = false;
        mutable bool mWantsCutGrass = false;
        Shader mHoledCaster; // For what has holes in its picture
        Shaders mCasterShaders; // For the shadow map, which only needs to know where things are
        TargetHandle mShadowMap{};
        int mShadowMapSize = 0; // For each cascade
        int mShadowSpaces = 0; // How many of those it has room for
        Cascades mCascades;
        VirtualShadows mVirtual;
        Matrix mLightViewProj{};
        LightCube mAround{}; // Where the eye is
        Vector3 mEye{};
        float mPixelsPerMetre = 700.0f;
        LightShadows mLightShadows;
        int mLightShadowSize = 0; // What's wanted, as there are none of those while they're in pages
        Nooks mNooks;
        Reflections mReflections;
        Rays mRays;
        std::unique_ptr<LightPatches> mpPatches; // Once they're wanted
        std::unique_ptr<Changes> mpChanges; // For those
        std::unique_ptr<PatchScreen> mpPatchScreen;
        std::size_t mPatchEye = 0; // The one whose turn it is to find patches
        Vector3 mPatchCentre{}; // Between both
        Paths mPaths;
        std::array<int, Rays::MOST_SOURCES> mSources{}; // Numbers in lights, with -1 for the sun and -2 for none
        float mKeptExposure = 1.0f; // While reflections are drawn
        Frustum mCasterFrustum{ Matrix{} };
        bool mHasShadowMap = false;
        bool mIsPlain = false;
        bool mHasLightShadows = false;
        bool mIsCasting = false;
        bool mIsSun = false;
        bool mIsReflecting = false;
        bool mIsFacing = false; // While those are in use
        bool mIsMarking = false; // The same for the marks
        bool mHasPages = false; // The sun's shadows are in pages rather than cascades
        bool mHasRays = false; // There's something to follow them through
        bool mHasPatches = false; // On the screen, this frame
    };
}
