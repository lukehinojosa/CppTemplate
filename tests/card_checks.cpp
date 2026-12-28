// Checks what only a graphics card can answer, and writes how it went for CardTests.cpp to read
#include <algorithm>
#include <array>
#include <cmath>
#include <span>
#include <string>

#include <raylib.h>

#include <core/Assert.h>
#include <engine/ComputeBuffer.h>
#include <engine/ComputeShader.h>
#include <engine/Graphics.h>
#include <engine/Storage.h>

#include "shaders/card_rays.comp.h"
#include "shaders/card_rays.frag.h"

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

int main(int count, char** ppArguments)
{
    if (count < 2)
    {
        return 1;
    }
    const std::string file = ppArguments[1];
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(64, 64, "Card Checks"); // Ends the program where there's no card to draw with
    if (!IsWindowReady() || !engine::graphics::hasRays())
    {
        return 0;
    }
    getReport() = "started\n";
    if (!engine::writeText(file, getReport())) // In case it doesn't get to the end
    {
        return 1;
    }
    checkRays();
    check(core::getNumFailedAsserts() == 0, "nothing went wrong on the way");
    CloseWindow();
    getReport() += "finished\n";
    return engine::writeText(file, getReport()) ? 0 : 1;
}
