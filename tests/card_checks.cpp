// Checks what only a graphics card can answer, and writes how it went for CardTests.cpp to read
#include <algorithm>
#include <array>
#include <cmath>
#include <numeric>
#include <span>
#include <string>
#include <vector>

#include <raylib.h>
#include <rlgl.h>

#include <core/Assert.h>
#include <engine/ComputeBuffer.h>
#include <engine/ComputeShader.h>
#include <engine/Graphics.h>
#include <engine/Input.h>
#include <engine/InputSystem.h>
#include <engine/Lighting.h>
#include <engine/Mesh.h>
#include <engine/PixelCanvas.h>
#include <engine/SandMap.h>
#include <engine/Storage.h>
#include <engine/View.h>
#include <engine/WaterDrops.h>
#include <engine/WaterLight.h>
#include <engine/WaterSurface.h>

#include "shaders/card_rays.comp.h"
#include "shaders/card_rays.frag.h"
#include "../libs/engine/src/WindowStandIn.h"
#include "WaterModel.h"

namespace
{
    constexpr std::size_t RAYS = 4;
    constexpr float MISSED = -1.0f; // The same as in card_rays.hlsli
    constexpr float NOT_FOLLOWED = -2.0f;
    constexpr std::array<engine::Vector4, RAYS> STARTS = { { { 0.0f, 5.0f, 0.0f, 0.0f }, { 5.0f, 5.0f, 0.0f, 0.0f }, { 20.0f, 5.0f, 0.0f, 0.0f }, { 0.5f, 9.0f, 0.5f, 0.0f } } };
    using Drops = std::array<engine::Vector4, RAYS>;

    std::string& getReport()
    {
        static std::string report;
        return report;
    }

    void check(bool isGood, const std::string& what)
    {
        CORE_ASSERT(!what.empty());
        getReport() += (isGood ? "good: " : "failed: ") + what + "\n";
    }

    void check(engine::ComputeBuffer& found, const std::array<float, RAYS>& expected, const std::string& what)
    {
        Drops drops{};
        const bool isRead = found.read(std::span<engine::Vector4>(drops));
        CORE_ASSERT(isRead);
        const bool isSame = std::equal(drops.begin(), drops.end(), expected.begin(), [](const engine::Vector4& drop, float each) { return std::abs(drop.x - each) < 0.001f; });
        check(isRead && isSame, what + ": " + std::to_string(drops[0].x) + " " + std::to_string(drops[1].x) + " " + std::to_string(drops[2].x) + " " + std::to_string(drops[3].x));
    }

    // A HUD over a red screen, enlarged on the way
    void checkOverlay()
    {
        constexpr int SIZE = 32;
        const Rectangle all = { 0.0f, 0.0f, SIZE * 2.0f, SIZE * 2.0f };
        engine::PixelCanvas overlay(SIZE, SIZE, engine::PixelCanvas::Kind::OVERLAY);
        overlay.load();
        overlay.begin();
        DrawRectangle(0, 0, SIZE / 2, SIZE / 2, { 255, 255, 255, 128 });
        DrawRectangle(SIZE / 2, 0, SIZE / 2, SIZE / 2, { 0, 255, 0, 255 });
        overlay.end();
        overlay.enlarge(all);
        const RenderTexture2D screen = LoadRenderTexture(SIZE * 2, SIZE * 2);
        BeginTextureMode(screen);
        ClearBackground({ 255, 0, 0, 255 });
        overlay.presentIn(all);
        EndTextureMode();
        Image seen = LoadImageFromTexture(screen.texture);
        ImageFlipVertical(&seen); // It's stored upside down
        const auto isNear = [&seen](int x, int y, Color wanted)
        {
            const Color found = GetImageColor(seen, x, y);
            return std::abs(found.r - wanted.r) <= 2 && std::abs(found.g - wanted.g) <= 2 && std::abs(found.b - wanted.b) <= 2;
        };
        check(isNear(SIZE, SIZE + SIZE / 2, { 255, 0, 0, 255 }), "what's behind an enlarged overlay shows where nothing is drawn");
        check(isNear(SIZE / 2, SIZE / 2, { 255, 128, 128, 255 }), "and half of it through what's half see-through");
        check(isNear(SIZE + SIZE / 2, SIZE / 2, { 0, 255, 0, 255 }), "but none of it through anything solid");
        UnloadImage(seen);
        UnloadRenderTexture(screen);
        overlay.unload();
    }

    // What a hosted game is told of a mouse and keys that aren't here
    void checkFarInput()
    {
        using engine::Key;
        using engine::MouseButton;
        const auto step = [](const auto& hold, const auto& look)
        {
            BeginWindowStandIn(10, 20, 400, 200, 2.0f, 0.016, false, false);
            FocusWindowStandIn();
            hold();
            look();
            EndWindowStandIn();
        };
        const auto nothing = []() {};
        ResetWindowStandIn();
        const engine::Vector2 before = engine::getMousePosition();
        const auto hold = []()
        {
            PointWindowStandIn(100.0f, 50.0f, 6.0f, -4.0f, 0.0f, 2.0f);
            HoldWindowStandInButton((int)MouseButton::RIGHT);
            HoldWindowStandInKey((int)Key::W, false);
            TypeIntoWindowStandIn('w');
        };
        step(hold, []()
        {
            const engine::Vector2 at = engine::getMousePosition();
            const engine::Vector2 moved = engine::getMouseMovement();
            check(IsWindowFocused() && engine::isMouseInWindow(), "a window counts as in use when someone plays from elsewhere");
            check(std::abs(at.x - 100.0f) < 0.01f && std::abs(at.y - 50.0f) < 0.01f, "the mouse there is where it's said to be");
            check(std::abs(moved.x - 6.0f) < 0.01f && std::abs(moved.y + 4.0f) < 0.01f && engine::getMouseWheel() == 2.0f, "it moves as it's said to");
            check(engine::isMousePressed(MouseButton::RIGHT) && !engine::isMouseDown(MouseButton::LEFT), "its button is pressed");
            engine::InputSystem input;
            input.update();
            check(engine::isKeyPressed(Key::W) && input.getPresses().size() == 2 && input.getPresses()[0].key == Key::W, "a key there is pressed");
            const int letter = engine::readTypedLetter();
            check(letter == 'w' && engine::readTypedLetter() == 0, "what's typed there arrives");
            engine::setMousePosition({ 30.0f, 40.0f });
            check(std::abs(engine::getMousePosition().x - 30.0f) < 0.01f, "the game can put it elsewhere");
        });
        step([]() { HoldWindowStandInKey((int)Key::W, true); }, []()
        {
            check(engine::isKeyDown(Key::W) && !engine::isKeyPressed(Key::W) && engine::isKeyRepeated(Key::W), "a held key is held, and repeated when it's said to be");
            check(engine::isMouseReleased(MouseButton::RIGHT), "a button that's let go of is released");
        });
        step(nothing, []() { check(engine::isKeyReleased(Key::W) && !engine::isKeyDown(Key::W), "so is a key"); });
        const engine::Vector2 after = engine::getMousePosition();
        check(after.x == before.x && after.y == before.y && !engine::isKeyDown(Key::W) && !engine::isMouseDown(MouseButton::RIGHT), "this computer's own aren't touched");
    }

    void checkFarPads()
    {
        engine::InputSystem input;
        engine::InputSystem::FarPads pads;
        constexpr int PAD = engine::InputSystem::FIRST_FAR_PAD + 1;
        pads[1].state.isConnected = true;
        pads[1].state.set(engine::PadButton::FACE_DOWN, true);
        pads[1].state.leftStick = { 0.0f, 1.0f };
        pads[1].canFeelMotion = true;
        pads[1].motion.turning = { 1.0f, 2.0f, 3.0f };
        pads[1].vendor = 0x054C;
        input.setFarPads(pads);
        input.update();
        check(input.getFirstGamepad() == PAD && input.hasGamepadLayout(PAD) && input.getGamepadVendor(PAD) == 0x054C, "a controller elsewhere is found");
        check(input.isGamepadButtonPressed(PAD, engine::PadButton::FACE_DOWN) && input.getPresses().size() == 1, "its button is pressed");
        check(input.getStick(PAD, engine::Stick::LEFT, 0.2f).y == 1.0f, "its stick is moved");
        check(!input.isMotionUsed() && input.getMotion(PAD).turning.y == 2.0f && input.isMotionUsed(), "it feels how it's moved once that's asked");
        input.rumble(PAD, { 1.0f, 0.5f, 5.0f });
        check(input.getFarRumble(1).heavy == 1.0f && input.getFarRumble(1).light == 0.5f && input.getFarRumble(0).heavy == 0.0f, "it's asked to shake");
        input.setFarPads({});
        input.update();
        check(input.isGamepadButtonReleased(PAD, engine::PadButton::FACE_DOWN) && !input.isGamepadConnected(PAD) && input.getFarRumble(1).heavy == 0.0f, "it's gone again");
    }

    // A cube two metres wide
    engine::graphics::RaySolid place(unsigned int shape, float x, float y, float red)
    {
        engine::graphics::RaySolid solid;
        CORE_ASSERT(shape != 0);
        solid.shape = shape;
        solid.place = { 1.0f, 0.0f, 0.0f, x, 0.0f, 1.0f, 0.0f, y, 0.0f, 0.0f, 1.0f, 0.0f };
        solid.color = { red, 0.0f, 0.0f, 1.0f };
        return solid;
    }

    void checkDrawing(const engine::ComputeBuffer& starts, const engine::ComputeBuffer& drops)
    {
        const ::Shader shader = LoadShaderFromMemory(nullptr, shaders::CARD_RAYS_FRAG);
        const RenderTexture2D target = LoadRenderTexture((int)RAYS, 1);
        const std::array<unsigned int, 2> buffers = { starts.getId(), drops.getId() };
        CORE_ASSERT(IsShaderValid(shader));
        CORE_ASSERT(IsRenderTextureValid(target));
        engine::graphics::setRayBuffers(buffers);
        BeginTextureMode(target);
        BeginShaderMode(shader);
        DrawRectangle(0, 0, (int)RAYS, 1, WHITE);
        EndShaderMode();
        EndTextureMode();
        const Image seen = LoadImageFromTexture(target.texture);
        bool isSame = true;
        for (int i = 0; i < (int)RAYS; i++)
        {
            const Color color = GetImageColor(seen, i, 0);
            isSame = isSame && color.r == 255 && color.g == 0 && color.b == 0;
        }
        check(isSame, "a shader that draws finds the same, and reads what was computed");
        engine::graphics::setRayBuffers({});
        UnloadImage(seen);
        UnloadRenderTexture(target);
        UnloadShader(shader);
    }

    void checkRays()
    {
        ::Mesh cube = GenMeshCube(2.0f, 2.0f, 2.0f);
        const unsigned int shape = engine::graphics::findRayShape(cube.vaoId, cube.vertexCount, cube.triangleCount * 3, false);
        engine::ComputeShader shader(shaders::CARD_RAYS_COMP);
        const engine::ComputeBuffer starts{ std::span<const engine::Vector4>(STARTS) };
        engine::ComputeBuffer drops(RAYS, sizeof(engine::Vector4));
        engine::ComputeBuffer later(RAYS, sizeof(engine::Vector4));
        check(shape != 0 && shader.isLoaded() && starts.isLoaded() && drops.isLoaded(), "a compute shader that follows rays loads");
        shader.set("starts", starts);
        shader.set("drops", drops);
        shader.set("count", (int)RAYS);
        shader.set("added", 0.0f);
        const auto run = [&shader]() { shader.run((int)RAYS); };

        engine::graphics::setRayScene(std::array{ place(shape, 0.0f, 0.0f, 0.0f), place(shape, 5.0f, 2.0f, 1.0f) });
        engine::graphics::followRays(true);
        run();
        // Before anything has been sent to the card, so that each has to keep the scene it was given
        engine::graphics::setRayScene(std::array{ place(shape, 0.0f, 1.0f, 0.0f) });
        shader.set("drops", later);
        shader.set("added", 0.5f);
        run();
        check(drops, { 4.0f, 102.0f, MISSED, 8.0f }, "rays meet what's below them");
        check(later, { 3.5f, MISSED + 0.5f, MISSED + 0.5f, 7.5f }, "rays meet things where they've moved to");

        shader.set("added", 0.0f);
        run();
        checkDrawing(starts, later);
        engine::graphics::followRays(false);
        run();
        check(later, { NOT_FOLLOWED, NOT_FOLLOWED, NOT_FOLLOWED, NOT_FOLLOWED }, "the way without rays is used when they're not to be followed");
        engine::graphics::followRays(true);
        engine::graphics::setRayScene({});
        shader.set("added", 1.0f);
        run();
        check(later, { NOT_FOLLOWED + 1.0f, NOT_FOLLOWED + 1.0f, NOT_FOLLOWED + 1.0f, NOT_FOLLOWED + 1.0f }, "and when there's nothing to meet");
        engine::graphics::followRays(false);
        UnloadMesh(cube);
    }
}

namespace
{
    // How bright a picture of the bounced light alone is
    struct Brightness
    {
        float least = 1000.0f;
        float most = 0.0f;
        float average = 0.0f;
    };

    // Two rooms beside each other with nothing between them but a thin wall. Everything in the first one glows.
    class Rooms
    {
    public:
        static constexpr int WIDTH = 160;
        static constexpr int HEIGHT = 90;
        static constexpr engine::Color PAINT = { 188, 188, 188, 255 };
        static constexpr engine::Color GLOW = { 100, 100, 100, 255 };

        Rooms() : mTarget(LoadRenderTexture(WIDTH, HEIGHT))
        {
            const bool isReady = mLighting.init(0);
            CORE_ASSERT(isReady && IsRenderTextureValid(mTarget));
            mLighting.sun.intensity = 0.0f;
            mLighting.surroundings = { {}, {}, {} };
            mLighting.shown = engine::SurfaceView::BOUNCED_LIGHT;
        }
        ~Rooms()
        {
            mLighting.unload();
            UnloadRenderTexture(mTarget);
        }
        Rooms(const Rooms&) = delete;
        Rooms& operator=(const Rooms&) = delete;

        // As games show it, in place of that light alone
        void showAll(engine::Bounces bounces)
        {
            CORE_ASSERT(bounces != engine::Bounces::NONE);
            mLighting.shown = engine::SurfaceView::LIT;
            mLighting.rays.bounces = bounces;
        }

        void draw(engine::Vector3 from, engine::Vector3 towards, int frames)
        {
            engine::ViewList views;
            const bool isKept = views.push(look(from, towards));
            CORE_ASSERT(isKept);
            drawLast(views, frames);
        }

        // As the right one of two eyes, while the left one is on the roof and only sees the sky
        void drawRight(engine::Vector3 from, engine::Vector3 towards, int frames)
        {
            engine::ViewList views;
            const bool isKept = views.push(look({ 0.6f, 3.5f, 0.6f }, { 0.7f, 9.0f, 0.6f })) && views.push(look(from, towards));
            CORE_ASSERT(isKept);
            drawLast(views, frames);
        }

        Brightness measure() const
        {
            const Image seen = LoadImageFromTexture(mTarget.texture);
            Brightness found;
            for (int i = 0; i < WIDTH * HEIGHT; i++)
            {
                const float light = engine::toLight(GetImageColor(seen, i % WIDTH, i / WIDTH)).y;
                found.least = std::min(found.least, light);
                found.most = std::max(found.most, light);
                found.average += light / (float)(WIDTH * HEIGHT);
            }
            UnloadImage(seen);
            CORE_ASSERT(found.least <= found.most);
            return found;
        }

    private:
        static constexpr float THICK = 0.1f;

        engine::View look(engine::Vector3 from, engine::Vector3 towards) const
        {
            CORE_ASSERT(engine::distance(from, towards) > 0.0f);
            const engine::Camera3D camera = { from, towards, { 0.0f, 1.0f, 0.0f }, 80.0f, engine::Projection::PERSPECTIVE };
            return engine::makeTextureView(camera, mTarget);
        }

        // Follows rays for all of them, but only the last one is seen
        void drawLast(const engine::ViewList& views, int frames)
        {
            CORE_ASSERT(frames > 0);
            const engine::View& view = views[views.size() - 1];
            for (int i = 0; i < frames; i++)
            {
                mLighting.renderRays(views, [this]() { drawWalls(); });
                engine::beginView(view, engine::BLACK);
                mLighting.apply(view);
                drawWalls();
                engine::endView(view);
                EndDrawing(); // So that the card gets on with it
                BeginDrawing();
            }
        }

        void drawBox(engine::Vector3 lowest, engine::Vector3 highest, bool isGlowing) const
        {
            CORE_ASSERT(lowest.x < highest.x && lowest.y < highest.y && lowest.z < highest.z);
            const engine::Vector3 size = highest - lowest;
            engine::Material material;
            material.pShader = &mLighting.getShader();
            material.color = PAINT;
            material.surface.glow = GLOW;
            material.surface.glowStrength = isGlowing ? 1.0f : 0.0f;
            engine::drawMesh(mCube, engine::makeScale(size) * engine::makeTranslation(lowest + size * 0.5f), material);
        }

        // From one corner of the inside to the other
        void drawRoom(engine::Vector3 low, engine::Vector3 high, bool isGlowing) const
        {
            CORE_ASSERT(low.y < high.y);
            constexpr float T = THICK * 0.5f; // Each room has half of the wall between them
            drawBox({ low.x - T, low.y - T, low.z - T }, { high.x + T, low.y, high.z + T }, isGlowing);
            drawBox({ low.x - T, high.y, low.z - T }, { high.x + T, high.y + T, high.z + T }, isGlowing);
            drawBox({ low.x - T, low.y, low.z - T }, { low.x, high.y, high.z + T }, isGlowing);
            drawBox({ high.x, low.y, low.z - T }, { high.x + T, high.y, high.z + T }, isGlowing);
            drawBox({ low.x, low.y, low.z - T }, { high.x, high.y, low.z }, isGlowing);
            drawBox({ low.x, low.y, high.z }, { high.x, high.y, high.z + T }, isGlowing);
        }

        void drawWalls() const
        {
            CORE_ASSERT(mCube.isLoaded());
            drawRoom({ 0.0f, 0.0f, 0.0f }, { 4.0f, 3.0f, 5.0f }, true);
            drawRoom({ 4.0f + THICK, 0.0f, 0.0f }, { 8.0f, 3.0f, 5.0f }, false);
        }

        engine::Lighting mLighting;
        engine::Mesh mCube = engine::Mesh::makeCube({ 1.0f, 1.0f, 1.0f });
        RenderTexture2D mTarget;
    };

    std::string describe(const Brightness& found)
    {
        return std::to_string(found.average) + " on average, from " + std::to_string(found.least) + " to " + std::to_string(found.most);
    }

    bool isClose(float found, float expected, float most)
    {
        return std::abs(found - expected) < expected * most;
    }

    // As games show it, after the light alone in the same rooms
    void checkFinished(Rooms& rooms, engine::Bounces bounces, float expected)
    {
        CORE_ASSERT(expected > 0.0f);
        const std::string name = bounces == engine::Bounces::FINE ? "fine" : "quick";
        rooms.showAll(bounces);
        rooms.draw({ 7.5f, 1.6f, 4.4f }, { 4.1f, 0.4f, 1.0f }, 20);
        const Brightness unlit = rooms.measure();
        check(unlit.most < expected * 0.1f && unlit.average < expected * 0.001f, "nor in the finished picture, " + name + ": " + describe(unlit));
        rooms.draw({ 0.6f, 1.6f, 0.6f }, { 3.5f, 0.8f, 4.5f }, 200);
        const Brightness lit = rooms.measure();
        // The walls' own glow and what they send on come to just as much, and paint shines a little on top
        const float shining = expected * 1.04f;
        check(isClose(lit.average, shining, 0.03f) && isClose(lit.least, shining, 0.1f) && isClose(lit.most, shining, 0.1f),
              "where a glowing room adds up to the same, " + name + ": " + describe(lit));
    }

    void checkPatches()
    {
        Rooms rooms;
        BeginDrawing();
        rooms.draw({ 0.6f, 1.6f, 0.6f }, { 3.5f, 0.8f, 4.5f }, 200);
        const Brightness glowing = rooms.measure();
        // Light that goes on for ever between walls that all send on the same part of it adds up to this
        const float expected = engine::toLight(Rooms::GLOW).y / (1.0f - engine::toLight(Rooms::PAINT).y);
        CORE_ASSERT(expected > 0.0f);
        check(isClose(glowing.average, expected, 0.03f) && isClose(glowing.least, expected, 0.1f) && isClose(glowing.most, expected, 0.1f),
              "bounced light adds up to " + std::to_string(expected) + ": " + describe(glowing));
        rooms.draw({ 7.5f, 1.6f, 4.4f }, { 4.1f, 0.4f, 1.0f }, 100);
        const Brightness dark = rooms.measure();
        // A single pixel where the wall meets something else can take a little from the other side
        check(dark.most < expected * 0.25f && dark.average < expected * 0.001f, "none comes through a thin wall: " + describe(dark));
        checkFinished(rooms, engine::Bounces::QUICK, expected);
        checkFinished(rooms, engine::Bounces::FINE, expected);
        Rooms others; // Which only the right eye has ever seen
        others.drawRight({ 0.6f, 1.6f, 0.6f }, { 3.5f, 0.8f, 4.5f }, 300);
        const Brightness right = others.measure();
        check(isClose(right.average, expected, 0.03f) && isClose(right.least, expected, 0.1f), "what only the right eye sees is lit as well: " + describe(right));
        EndDrawing();
    }

    // Two spots far enough apart to be in tiles of their own
    void checkSandMap()
    {
        engine::PaintedGround ground(32);
        engine::PaintedGround::Shares shares{};
        shares[(std::size_t)engine::GroundSurface::SAND] = 1.0f;
        const engine::GroundArea area = ground.getArea();
        for (int z = area.lowest.z; z <= area.highest.z; z++)
        {
            for (int x = area.lowest.x; x <= area.highest.x; x++)
            {
                ground.setShares({ x, z }, shares);
            }
        }
        engine::LooseSand sand;
        sand.lieOn(ground, {});
        engine::SandMap map;
        map.follow(sand, {});
        check(map.countSent() == 0, "sand that nobody touched sends nothing");
        const float dug = sand.dig({ 16, 16 }, 0.1f) + sand.dig({ 116, 16 }, 0.1f);
        CORE_ASSERT(dug > 0.0f);
        map.follow(sand, {});
        const int first = map.countSent();
        check(first == (int)sand.getTileCount() && first > 0, "each tile that was dug is sent once: " + std::to_string(first));
        map.follow(sand, {});
        check(map.countSent() == first, "and not again while it lies still");
        const float more = sand.dig({ 16, 16 }, 0.1f);
        CORE_ASSERT(more > 0.0f);
        map.follow(sand, {});
        check(map.countSent() == first + 1, "only the one that changed is sent again: " + std::to_string(map.countSent()));
        map.follow(sand, { 1000.0f, 0.0f, 0.0f });
        check(map.countSent() == first * 2 + 1, "all are taken out once they're far away: " + std::to_string(map.countSent()));
        CORE_ASSERT(sand.getTileCount() > 0);
    }
}

namespace
{
    constexpr int POOL = engine::WaterSurface::LEAST_ACROSS;

    // Bumps, two of which stick out, and deeper on the side that waves come from
    std::vector<float> makePoolGround()
    {
        std::vector<float> ground((std::size_t)POOL * POOL);
        for (std::size_t i = 0; i < ground.size(); i++)
        {
            const float x = (float)(i % POOL);
            const float z = (float)(i / POOL);
            ground[i] = 0.004f * x - 0.4f + 0.12f * std::sin(x * 0.21f) * std::cos(z * 0.17f) + 0.03f * std::sin(x * 1.1f + z * 0.9f);
        }
        CORE_ASSERT(ground.front() < 0.0f);
        return ground;
    }

    // The same steps on the card and on the processor
    // Water goes back to a moment that was kept
    void checkRewoundWater(engine::WaterSurface& water)
    {
        std::vector<engine::WaterSurface::Cell> after((std::size_t)(POOL * POOL));
        std::vector<float> before(after.size());
        for (std::size_t i = 0; i < before.size(); i++)
        {
            before[i] = water.read((int)i % POOL, (int)i / POOL).depth;
        }
        const engine::WaterSurface::Kept kept = water.keep();
        for (int i = 0; i < 60; i++)
        {
            water.update(engine::WaterSurface::STEP);
        }
        water.putBack(kept);
        const bool isRead = water.readAll(after);
        float off = 0.0f;
        for (std::size_t i = 0; i < after.size(); i++)
        {
            off = std::max(off, std::abs(after[i].depth - before[i]));
        }
        CORE_ASSERT(!before.empty());
        check(isRead && kept.countBytes() > 0 && *std::max_element(before.begin(), before.end()) > 0.1f && off < 0.001f, "water goes back to how it was, to " + std::to_string(off) + " m");
    }

    // Deep water comes to rest without foam, goes along with what runs into it, and is always as high where it's held
    void checkDeepWater()
    {
        engine::WaterSurface water;
        const std::vector<float> ground((std::size_t)(POOL * POOL), -3.0f);
        const bool isStarted = water.start({ .size = 8.0f, .detail = 0.0625f, .isSea = false, .soaksIn = false }, ground);
        check(isStarted, "deep water starts");
        if (!isStarted)
        {
            return;
        }
        water.pour({ 1.0f, 0.5f }, 0.05f);
        water.setCurrents({ { .place = { -1.0f, 0.0f }, .radius = 2.0f, .speed = { 0.0f, 0.5f } } });
        water.setMouth({ .place = { 3.0f, 0.0f }, .radius = 1.0f, .level = 0.05f });
        for (int i = 0; i < 900; i++)
        {
            water.update(i % 3 == 0 ? 0.0165f : 0.0095f);
        }
        std::vector<engine::WaterSurface::Cell> cells(ground.size());
        const bool isRead = water.readAll(cells);
        const float foamiest = std::accumulate(cells.begin(), cells.end(), 0.0f, [](float most, const engine::WaterSurface::Cell& cell) { return std::max(most, cell.foam); });
        const auto findAt = [&cells, &water](engine::Vector2 place) { return cells[(std::size_t)((int)(place.y / water.getCell()) + POOL / 2) * POOL + (std::size_t)((int)(place.x / water.getCell()) + POOL / 2)]; };
        CORE_ASSERT(!cells.empty());
        check(isRead && foamiest < 0.1f, "deep water doesn't foam by itself, but for " + std::to_string(foamiest));
        check(isRead && findAt({ -1.0f, 0.0f }).w > 0.05f, "it goes along with what runs into it, by " + std::to_string(findAt({ -1.0f, 0.0f }).w) + " m/s");
        check(isRead && std::abs(findAt({ 3.0f, 0.0f }).depth - 3.05f) < 0.002f, "it's as high as it's held, " + std::to_string(findAt({ 3.0f, 0.0f }).depth) + " m");
    }

    // How much water is left on ground that drinks here, swallows it there and lets none in elsewhere, with a spring, a drain and
    // more all over
    double weighSoaked(engine::WaterDetail fineness)
    {
        const engine::WaterSettings settings = { .size = 24.0f, .detail = 0.25f, .isSea = false, .fineness = fineness };
        const int across = engine::WaterSurface::countAcross(settings);
        const std::size_t count = (std::size_t)across * (std::size_t)across;
        std::vector<engine::WaterSurface::Soil> soil(count);
        for (std::size_t i = 0; i < count; i++)
        {
            const std::size_t part = i % (std::size_t)across * 4 / (std::size_t)across;
            soil[i] = part == 0 ? engine::WaterSurface::Soil{ 0.05f, 0.0f } : part == 1 ? engine::WaterSurface::Soil{ 0.05f, 1.0f } : part == 2 ? engine::WaterSurface::Soil{ -0.5f, 0.0f } : engine::WaterSurface::Soil{};
        }
        engine::WaterSurface water;
        CORE_ASSERT(count > 0);
        if (!water.start(settings, std::vector<float>(count, -0.5f), {}, soil))
        {
            return 0.0;
        }
        water.setSprings({ { .place = { 8.0f, 0.0f }, .radius = 1.0f, .flow = 3.0f }, { .place = { 8.0f, 8.0f }, .radius = 2.0f, .flow = -1.0f } });
        water.even(0.02f);
        for (int i = 0; i < 120; i++)
        {
            i == 60 ? water.setSoil({ 0, 0 }, {}) : void(); // Sealed while it flows
            water.update(1.0f / 60.0f);
        }
        std::vector<engine::WaterSurface::Cell> cells(count);
        CORE_ASSERT(cells.size() == soil.size());
        return water.readAll(cells) ? std::accumulate(cells.begin(), cells.end(), 0.0, [](double sum, const engine::WaterSurface::Cell& cell) { return sum + (double)cell.depth; }) * (double)(water.getCell() * water.getCell()) : 0.0;
    }

    void checkSoaking()
    {
        const double onCard = weighSoaked(engine::WaterDetail::FULL);
        const double onProcessor = weighSoaked(engine::WaterDetail::PLAIN);
        CORE_ASSERT(onCard >= 0.0);
        CORE_ASSERT(onProcessor >= 0.0);
        check(onCard > 100.0 && onCard < 280.0 && std::abs(onCard - onProcessor) < onProcessor * 0.01, "the ground drinks as much on the card as on the processor: " + std::to_string(onCard) + " and " + std::to_string(onProcessor) + " cubic metres are left");
    }

    // Waves only move light about under water, so from far enough away there has to be as much as came in
    void checkWaterLight()
    {
        constexpr int SIDE = 4;
        engine::WaterLight light;
        const bool isReady = light.prepare({ 0.6f, 0.8f }, 1.0f, 0.5f);
        check(isReady, "small waves are made");
        if (!isReady)
        {
            return;
        }
        engine::WaterShade shade;
        light.addTo(shade, {}, 8.0f);
        const Texture2D pattern = { shade.pattern.id, shade.pattern.width, shade.pattern.height, shade.pattern.mipmaps, shade.pattern.format };
        const RenderTexture2D target = LoadRenderTexture(SIDE, SIDE);
        BeginTextureMode(target);
        ClearBackground(BLACK);
        rlDisableColorBlend();
        DrawTexturePro(pattern, { 0.0f, 0.0f, (float)pattern.width, (float)pattern.height }, { 0.0f, 0.0f, (float)SIDE, (float)SIDE }, {}, 0.0f, { 128, 128, 128, 255 });
        rlDrawRenderBatchActive();
        rlEnableColorBlend();
        EndTextureMode();
        const Image seen = LoadImageFromTexture(target.texture);
        float off = 0.0f;
        for (int i = 0; i < SIDE * SIDE; i++)
        {
            const Color color = GetImageColor(seen, i % SIDE, i / SIDE);
            off = std::max({ off, std::abs((float)color.r / 128.0f - 1.0f), std::abs((float)color.g / 128.0f - 1.0f), std::abs((float)color.b / 128.0f - 1.0f) });
        }
        UnloadImage(seen);
        UnloadRenderTexture(target);
        CORE_ASSERT(shade.isAny());
        check(off < 0.15f, "light under water adds up to what came in, to " + std::to_string(off));
    }

    // Where foam is on the average, as x, and how much there is, as y
    engine::Vector2 weighFoam(engine::WaterSurface& water)
    {
        std::vector<engine::WaterSurface::Cell> cells((std::size_t)(POOL * POOL));
        check(water.readAll(cells), "foam can be read back");
        engine::Vector2 sum{};
        for (std::size_t i = 0; i < cells.size(); i++)
        {
            sum.x += cells[i].foam * water.findPlace((int)i % POOL, 0).x;
            sum.y += cells[i].foam;
        }
        CORE_ASSERT(sum.y >= 0.0f);
        return { sum.y > 0.0f ? sum.x / sum.y : 0.0f, sum.y };
    }

    // Drops that something threw up come down again, and are gone
    void checkDrops(engine::WaterSurface& water)
    {
        engine::WaterDrops drops;
        drops.update(water, 1.0f, engine::WaterSurface::STEP);
        check(drops.countAll() == 0, "still water throws up no drops");
        drops.splash({ .place = { 0.0f, 0.1f, 0.0f }, .radius = 0.2f, .speed = { 0.0f, -3.0f, 0.0f }, .drops = 500.0f });
        drops.update(water, 1.0f, engine::WaterSurface::STEP);
        const std::size_t thrown = drops.countAll();
        for (int i = 0; i < 400; i++)
        {
            drops.update(water, 0.0f, 0.02f);
        }
        const std::size_t left = drops.countAll();
        CORE_ASSERT(left <= thrown);
        check(thrown == 500 && left == 0, "drops fly up and land, " + std::to_string(thrown) + " of them, with " + std::to_string(left) + " left");
    }

    // What something pushes aside spreads as rings, and there's as much water as before once it's out again
    void checkStirring()
    {
        constexpr int WIDE = 6;
        engine::WaterSurface water;
        const std::vector<float> ground((std::size_t)POOL * POOL, -0.4f);
        const bool isStarted = water.start({ .size = 8.0f, .detail = 0.0625f, .isSea = false, .waveHeight = 0.0f, .soaksIn = false, .foam = 0.0f }, ground);
        check(isStarted, "a pool to stir starts");
        std::vector<engine::WaterSurface::Cell> cells(ground.size());
        const auto measure = [&water, &cells]
        {
            const bool isRead = water.readAll(cells);
            const double whole = std::accumulate(cells.begin(), cells.end(), 0.0, [](double sum, const engine::WaterSurface::Cell& cell) { return sum + (double)cell.depth; });
            return isRead ? whole / (double)cells.size() : -1.0;
        };
        const auto stir = [&water](float rises, engine::Vector2 speed)
        {
            std::vector<engine::WaterSurface::Stir> stirs;
            stirs.reserve((std::size_t)WIDE * WIDE);
            for (int i = 0; i < WIDE * WIDE; i++)
            {
                stirs.push_back({ .at = (POOL / 2 + i / WIDE) * POOL + POOL / 2 + i % WIDE, .rises = rises, .speed = speed, .share = 0.5f });
            }
            water.stir(stirs);
        };
        const double before = measure();
        stir(0.1f, { 1.0f, 0.0f });
        for (int i = 0; i < 40; i++)
        {
            water.update(engine::WaterSurface::STEP);
        }
        const double during = measure();
        float ring = 0.0f; // The highest of it, well away from there
        for (int i = 12; i < 32; i++)
        {
            ring = std::max(ring, std::abs(cells[(std::size_t)(POOL / 2) * POOL + POOL / 2 + (std::size_t)i].depth - 0.4f));
        }
        stir(-0.1f, {});
        for (int i = 0; i < 40; i++)
        {
            water.update(engine::WaterSurface::STEP);
        }
        const double after = measure();
        const double added = 0.1 * WIDE * WIDE / ((double)POOL * POOL);
        CORE_ASSERT(before > 0.0);
        check(std::abs(during - before - added) < added * 0.02, "what's pushed aside is still there, " + std::to_string((during - before) / added) + " of it");
        check(std::abs(after - before) < added * 0.02, "and as much water as before once it's out, to " + std::to_string((after - before) / added));
        check(ring > 0.0005f, "it makes rings, " + std::to_string(ring) + " m high");
    }

    void checkFoam()
    {
        engine::WaterSurface water;
        const std::vector<float> ground((std::size_t)POOL * POOL, -0.2f);
        if (!water.start({ .size = 8.0f, .detail = 0.0625f, .isSea = false, .waveHeight = 0.0f, .soaksIn = false }, ground))
        {
            check(false, "a pool starts");
            return;
        }
        const auto flowOn = [&water](int steps) {
            for (int i = 0; i < steps; i++)
            {
                water.update(engine::WaterSurface::STEP);
            }
        };
        flowOn(60);
        check(weighFoam(water).y <= 0.0f, "still water doesn't foam");
        checkDrops(water);
        engine::WaterSettings settings = water.getSettings();
        settings.foam = 0.0f; // So there's only what's put there
        water.suit(settings);
        water.foam({ 0.0f, 0.0f }, 1.0f, 0.5f);
        flowOn(2);
        const engine::Vector2 before = weighFoam(water);
        water.pour({ -3.0f, 0.0f }, 2.0f, 0.8f);
        flowOn(180);
        const engine::Vector2 after = weighFoam(water);
        CORE_ASSERT(before.y > 0.0f);
        check(std::abs(before.x) < 0.05f && after.x > 0.1f, "foam goes along with the water, " + std::to_string(after.x - before.x) + " m");
        check(after.y > 0.0f && after.y < before.y, "and there's less of it as time goes on, " + std::to_string(after.y) + " of " + std::to_string(before.y));
    }

    // In metres on one cell
    double weighWater(engine::WaterSurface& water)
    {
        std::vector<engine::WaterSurface::Cell> cells((std::size_t)POOL * POOL);
        CORE_ASSERT(!cells.empty());
        check(water.readAll(cells), "all of the water can be read back");
        double all = 0.0;
        std::for_each(cells.begin(), cells.end(), [&all](const engine::WaterSurface::Cell& cell) { all += cell.depth; });
        CORE_ASSERT(std::isfinite(all));
        return all;
    }

    // What's left on ground that jumps up has to stay below, or it hangs in front of whoever stands there
    void checkJumpingGround()
    {
        engine::WaterSurface water;
        const std::vector<float> ground((std::size_t)POOL * POOL, -0.01f);
        if (!water.start({ .size = 8.0f, .detail = 0.0625f, .isSea = false, .waveHeight = 0.0f, .soaksIn = false }, ground))
        {
            check(false, "a shallow pool starts");
            return;
        }
        engine::WaterSurface::Block pillar{};
        engine::WaterSurface::Block flat{};
        flat.fill(-0.01f);
        pillar.fill(-0.01f);
        std::fill(pillar.begin() + 64, pillar.begin() + 192, 1.7f);
        const double before = weighWater(water);
        for (int i = 0; i < 200; i++)
        {
            water.setGround({ 2, 2 }, i % 2 == 0 ? pillar : flat);
            water.update(engine::WaterSurface::STEP);
        }
        const double after = weighWater(water);
        check(std::abs(after - before) < before * 0.0005, "none of a film of water is lost where ground goes up and down 100 times, " + std::to_string(after / before) + " of it is there");
        water.setGround({ 2, 2 }, pillar);
        water.update(engine::WaterSurface::STEP);
        std::vector<engine::WaterSurface::Cell> cells(ground.size());
        const bool isRead = water.readAll(cells);
        constexpr int AT = 2 * engine::WaterSurface::BLOCK + 8;
        check(isRead && cells[(std::size_t)AT * POOL + AT].depth <= 0.0f && cells[(std::size_t)AT * POOL + 8].depth > 0.005f, "a film of water doesn't go up with ground that jumps");
        CORE_ASSERT(isRead);
    }

    void checkWater()
    {
        const engine::WaterSettings settings = { .size = 8.0f, .detail = 0.0625f, .isSea = true, .way = { 1.0f, 0.0f }, .waveHeight = 0.3f, .wavePeriod = 1.5f, .soaksIn = false };
        const std::vector<float> ground = makePoolGround();
        engine::WaterSurface water;
        const bool isStarted = water.start(settings, ground);
        check(isStarted, "water starts");
        if (!isStarted)
        {
            return;
        }
        model::WaterModel model(POOL, { .cell = water.getCell(), .isSea = true });
        model.ground = ground;
        // With the waves that are already under way
        std::vector<engine::WaterSurface::Cell> cells(ground.size());
        check(water.readAll(cells), "water can be read back");
        for (std::size_t i = 0; i < cells.size(); i++)
        {
            model.at((int)i % POOL, (int)i / POOL) = { cells[i].depth, cells[i].u, cells[i].w };
        }
        std::transform(water.getWaves().begin(), water.getWaves().end(), model.rules.waves.begin(), [](const engine::Vector4& wave) { return model::Wave{ wave.x, wave.y, wave.z, wave.w }; });
        for (int i = 0; i < 180; i++)
        {
            water.update(engine::WaterSurface::STEP);
            model.step();
        }
        const bool isRead = water.readAll(cells);
        float depthOff = 0.0f;
        float speedOff = 0.0f;
        for (std::size_t i = 0; i < cells.size(); i++)
        {
            const model::Cell& expected = model.at((int)i % POOL, (int)i / POOL);
            depthOff = std::max(depthOff, std::abs(cells[i].depth - expected.depth));
            speedOff = std::max({ speedOff, std::abs(cells[i].u - expected.u), std::abs(cells[i].w - expected.w) });
        }
        CORE_ASSERT(model.getFastest() > 0.1f);
        check(isRead && depthOff < 0.002f && speedOff < 0.05f, "water flows the same as on the processor, to " + std::to_string(depthOff) + " m and " + std::to_string(speedOff) + " m/s, at most " + std::to_string(model.getFastest()));
        checkRewoundWater(water);
        checkJumpingGround();
    }
}

namespace
{
    constexpr int VIDEO_WIDTH = 640;
    constexpr int VIDEO_HEIGHT = 360;
    constexpr int VIDEO_ROW = 640; // Whole blocks of 16
    constexpr int VIDEO_ROWS = 368;

    // A square that moves over a slope from dark to light, on blue that turns to red
    std::vector<std::uint8_t> paintPlanes(int frame)
    {
        std::vector<std::uint8_t> planes((std::size_t)(VIDEO_ROW * VIDEO_ROWS * 3 / 2));
        for (int y = 0; y < VIDEO_ROWS; y++)
        {
            for (int x = 0; x < VIDEO_ROW; x++)
            {
                const bool isSquare = x >= frame * 6 && x < frame * 6 + 80 && y >= 100 && y < 180;
                planes[(std::size_t)(y * VIDEO_ROW + x)] = (std::uint8_t)(isSquare ? 235 : 40 + x * 100 / VIDEO_ROW);
                const std::size_t color = (std::size_t)((VIDEO_ROWS + y / 2) * VIDEO_ROW + x);
                planes[color] = (std::uint8_t)(x % 2 == 0 ? 160 - x / 10 : 96 + x / 10);
            }
        }
        return planes;
    }

    // Films a few pictures, and writes both the video and what went into it if there's somewhere to
    void checkVideo(const char* pFile)
    {
        constexpr int FRAMES = 60;
        constexpr int SECOND_WHOLE = 40;
        const unsigned int video = engine::graphics::makeVideo({ VIDEO_WIDTH, VIDEO_HEIGHT, 60, 6000000 });
        const unsigned int buffer = engine::graphics::makeSharedBuffer(nullptr, (std::size_t)(VIDEO_ROW * VIDEO_ROWS * 3 / 2));
        std::vector<std::uint8_t> all;
        std::vector<std::uint8_t> input;
        std::array<std::size_t, FRAMES> sizes{};
        std::array<bool, FRAMES> areWhole{};
        int added = 0;
        int taken = 0;
        check(video != 0, "the card can make video");
        for (int tries = 0; tries < 20000 && taken < FRAMES && video != 0; tries++)
        {
            std::vector<std::uint8_t> bytes;
            bool isWhole = false;
            const std::vector<std::uint8_t> planes = paintPlanes(added);
            engine::graphics::updateSharedBuffer(buffer, planes.data(), 0, planes.size());
            if (added < FRAMES && engine::graphics::addPicture(video, buffer, added == SECOND_WHOLE))
            {
                input.insert(input.end(), planes.begin(), planes.end());
                added++;
            }
            if (engine::graphics::takePicture(video, bytes, isWhole))
            {
                all.insert(all.end(), bytes.begin(), bytes.end());
                sizes[(std::size_t)taken] = bytes.size();
                areWhole[(std::size_t)taken] = isWhole;
                taken++;
            }
        }
        const std::array<std::uint8_t, 5> start = { 0, 0, 0, 1, 0x67 };
        check(taken == FRAMES && std::none_of(sizes.begin(), sizes.end(), [](std::size_t size) { return size == 0; }), "every picture came out: " + std::to_string(taken));
        check(areWhole[0] && areWhole[SECOND_WHOLE] && std::count(areWhole.begin(), areWhole.end(), true) == 2, "only the first and the one asked for are whole");
        check(all.size() > start.size() && std::equal(start.begin(), start.end(), all.begin()), "it begins with what players need to know");
        check(sizes[0] > sizes[20], "the others only say what changed: " + std::to_string(sizes[0]) + " and " + std::to_string(sizes[20]));
        if (pFile != nullptr)
        {
            const std::string file = pFile;
            check(engine::writeText(file + ".h264", std::string(all.begin(), all.end())) && engine::writeText(file + ".yuv", std::string(input.begin(), input.end())), "it's written");
        }
        engine::graphics::freeSharedBuffer(buffer);
        engine::graphics::freeVideo(video);
    }
}

int main(int count, char** ppArguments)
{
    if (count < 2)
    {
        return 1;
    }
    const std::string file = ppArguments[1];
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    engine::graphics::setVideoWanted(true);
    InitWindow(64, 64, "Card Checks"); // Ends the program where there's no card to draw with
    const bool hasRays = IsWindowReady() && engine::graphics::hasRays();
    if (!IsWindowReady() || (!hasRays && !engine::graphics::hasCompute()))
    {
        return 0;
    }
    getReport() = "started\n";
    if (!engine::writeText(file, getReport())) // In case it doesn't get to the end
    {
        return 1;
    }
    if (count > 2) // Just a film, to look at with something else
    {
        checkVideo(ppArguments[2]);
        CloseWindow();
        return engine::writeText(file, getReport()) ? 0 : 1;
    }
    checkFarInput();
    checkFarPads();
    checkOverlay();
    checkSandMap();
    if (engine::graphics::hasCompute())
    {
        checkWater();
        checkFoam();
        checkStirring();
        checkWaterLight();
        checkDeepWater();
        checkSoaking();
    }
    if (hasRays)
    {
        checkRays();
        checkPatches();
    }
    if (engine::graphics::hasVideo())
    {
        checkVideo(nullptr);
    }
    check(core::getNumFailedAsserts() == 0, "nothing went wrong on the way");
    CloseWindow();
    getReport() += "finished\n";
    return engine::writeText(file, getReport()) ? 0 : 1;
}
