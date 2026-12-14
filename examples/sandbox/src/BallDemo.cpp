#include "BallDemo.h"

#include "shaders/ball.frag.h"
#include "shaders/ball.vert.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <imgui.h>
#include <raylib.h>
#include <core/Assert.h>
#include <engine/ShaderUtils.h>

namespace
{
    constexpr Vector3 BOX_CENTER = { -26.0f, 16.0f, -8.0f };
    constexpr float BOX_HALF_SIZE = 8.0f;
    constexpr int MIN_BALLS = 500;
    constexpr int MAX_BALLS = 200000;
}

BallDemo::BallDemo()
{
    const Shader shader = engine::loadPortableShader(shaders::BALL_VERT, shaders::BALL_FRAG);
    mSunLocation = GetShaderLocation(shader, "sunDirection");
    mRangeLocation = GetShaderLocation(shader, "heightRange");
    CORE_ASSERT(mSunLocation >= 0);
    CORE_ASSERT(mRangeLocation >= 0);
    mMaterial = LoadMaterialDefault();
    mMaterial.shader = shader;
    mMesh = GenMeshSphere(1.0f, 8, 12);

    // Runs on the CPU until WebGPU has started, then moves to the GPU
    spawn();
    mGpu.start();
}

BallDemo::~BallDemo()
{
    UnloadMesh(mMesh);
    UnloadMaterial(mMaterial); // Also frees its shader
}

bool BallDemo::isOnGpu() const
{
    return mWanted == Device::GPU && mGpu.isReady() && mGpuBalls.isReady();
}

const std::vector<gpu::Float4>& BallDemo::getSpheres() const
{
    return isOnGpu() ? mGpuBalls.getSpheres() : mCpuBalls.getSpheres();
}

void BallDemo::spawn()
{
    if (!CORE_ASSERT(mCount >= MIN_BALLS && mCount <= MAX_BALLS))
    {
        return;
    }

    // A lattice through the top of the box, spaced so every ball fits
    const float width = 2.0f * BOX_HALF_SIZE;
    const float spacing = std::cbrt(width * width * (1.4f * BOX_HALF_SIZE) / (float)mCount);
    const int perRow = std::max(1, (int)(width / spacing));
    CORE_ASSERT(spacing > 0.0f);
    mRandom.seed(1234);
    mNewSpheres.clear();
    mNewVelocities.clear();
    mNewSpheres.reserve((std::size_t)mCount);
    mNewVelocities.reserve((std::size_t)mCount);
    for (int i = 0; i < mCount; i++)
    {
        addBall(i, perRow, spacing);
    }

    mCpuBalls.reset(mNewSpheres, mNewVelocities, BOX_HALF_SIZE);
    if (mGpuBalls.isReady() && !mGpuBalls.reset(mNewSpheres, mNewVelocities, BOX_HALF_SIZE))
    {
        TraceLog(LOG_WARNING, "GPU: no room for the balls, staying on the CPU");
        mWanted = Device::CPU;
    }
}

void BallDemo::addBall(int index, int perRow, float spacing)
{
    CORE_ASSERT(index >= 0);
    CORE_ASSERT(perRow > 0);
    const float half = BOX_HALF_SIZE;
    const float maxRadius = std::min(0.25f, spacing * 0.45f);
    const int x = index % perRow;
    const int z = (index / perRow) % perRow;
    const int y = index / (perRow * perRow);
    std::uniform_real_distribution<float> unit(0.0f, 1.0f);
    const float radius = maxRadius * (0.6f + 0.4f * unit(mRandom));
    mNewSpheres.push_back(
        { -half + spacing * ((float)x + 0.5f), half - spacing * ((float)y + 0.5f), -half + spacing * ((float)z + 0.5f), radius });
    const float inverseMass = std::pow(maxRadius / radius, 3.0f);
    const float speedX = (unit(mRandom) - 0.5f) * 4.0f;
    const float speedZ = (unit(mRandom) - 0.5f) * 4.0f;
    mNewVelocities.push_back({ speedX, 0.0f, speedZ, inverseMass });
}

bool BallDemo::copyToGpu()
{
    if (mGpuBalls.reset(mCpuBalls.getSpheres(), mCpuBalls.getVelocities(), BOX_HALF_SIZE))
    {
        return true;
    }
    TraceLog(LOG_WARNING, "GPU: no room for the balls, staying on the CPU");
    return false;
}

void BallDemo::use(Device device)
{
    if (!CORE_ASSERT(device == Device::CPU || mGpuBalls.isReady()))
    {
        return;
    }

    const bool wasOnGpu = isOnGpu();
    mWanted = device;
    if (wasOnGpu == isOnGpu())
    {
        return;
    }

    // Hand the current state across, so switching doesn't restart the simulation
    if (!isOnGpu())
    {
        mCpuBalls.reset(mGpuBalls.getSpheres(), mGpuBalls.getVelocities(), BOX_HALF_SIZE);
    }
    else if (!copyToGpu())
    {
        mWanted = Device::CPU;
    }
    CORE_ASSERT(!getSpheres().empty());
}

void BallDemo::onFixedUpdate(double dt)
{
    CORE_ASSERT(dt > 0.0);
    if (isOnGpu())
    {
        mGpuBalls.step((float)dt, mSettings);
        return;
    }
    const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    mCpuBalls.step((float)dt, mSettings);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
    CORE_ASSERT(ms >= 0.0);
    mCpuStepMS = mCpuStepMS * 0.9 + ms * 0.1;
}

void BallDemo::startOnGpu()
{
    CORE_ASSERT(!mGpuInitDone);
    CORE_ASSERT(mGpu.isReady());
    mGpuInitDone = true;
    if (!mGpuBalls.init(mGpu))
    {
        TraceLog(LOG_WARNING, "GPU: could not build the ball simulation, staying on the CPU");
    }
    else if (mWanted == Device::GPU && copyToGpu())
    {
        TraceLog(LOG_INFO, "GPU: balls now run on %s", mGpu.getStatus().c_str());
    }
    else
    {
        mWanted = Device::CPU;
    }
}

void BallDemo::onUpdate()
{
    CORE_ASSERT(mCount >= MIN_BALLS && mCount <= MAX_BALLS);
    mGpu.poll();
    if (!mGpuInitDone && mGpu.getState() == gpu::ContextState::READY)
    {
        startOnGpu();
    }
    else if (!mGpuInitDone && mGpu.getState() == gpu::ContextState::UNAVAILABLE)
    {
        mGpuInitDone = true;
        TraceLog(LOG_WARNING, "GPU: %s, balls stay on the CPU", mGpu.getStatus().c_str());
    }
    if (isOnGpu())
    {
        (void)mGpuBalls.poll(); // Nothing new just means drawing the same balls again
        mGpuBalls.requestReadback();
    }
    CORE_ASSERT(!isOnGpu() || mGpuInitDone);
}

void BallDemo::fillTransforms()
{
    const std::vector<gpu::Float4>& spheres = getSpheres();
    CORE_ASSERT(spheres.size() <= (std::size_t)MAX_BALLS);
    mTransforms.resize(spheres.size());
    for (std::size_t i = 0; i < spheres.size(); i++)
    {
        const gpu::Float4& sphere = spheres[i];
        Matrix& matrix = mTransforms[i];
        matrix = Matrix{};
        matrix.m0 = sphere.w;
        matrix.m5 = sphere.w;
        matrix.m10 = sphere.w;
        matrix.m12 = BOX_CENTER.x + sphere.x;
        matrix.m13 = BOX_CENTER.y + sphere.y;
        matrix.m14 = BOX_CENTER.z + sphere.z;
        matrix.m15 = 1.0f;
    }
    CORE_ASSERT(mTransforms.size() == spheres.size());
}

void BallDemo::onDraw3D(Vector3 sunDirection)
{
    CORE_ASSERT(mSunLocation >= 0 && mRangeLocation >= 0);
    CORE_ASSERT(mMesh.vertexCount > 0);
    fillTransforms();
    const float range[2] = { BOX_CENTER.y - BOX_HALF_SIZE, BOX_CENTER.y + BOX_HALF_SIZE };
    SetShaderValue(mMaterial.shader, mSunLocation, &sunDirection, SHADER_UNIFORM_VEC3);
    SetShaderValue(mMaterial.shader, mRangeLocation, range, SHADER_UNIFORM_VEC2);
    if (!mTransforms.empty())
    {
        DrawMeshInstanced(mMesh, mMaterial, mTransforms.data(), (int)mTransforms.size());
    }
    const float size = BOX_HALF_SIZE * 2.0f;
    DrawCubeWires(BOX_CENTER, size, size, size, Color{ 220, 220, 230, 255 });
}

void BallDemo::onGui()
{
    CORE_ASSERT(!mCpuBalls.getSpheres().empty());
    ImGui::Separator();
    ImGui::Text("Balls: %zu", getSpheres().size());
    ImGui::TextWrapped("WebGPU: %s", mGpu.getStatus().c_str());
    const bool onGpu = isOnGpu();
    if (ImGui::RadioButton("CPU", !onGpu))
    {
        use(Device::CPU);
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(!mGpu.isReady() || !mGpuBalls.isReady());
    if (ImGui::RadioButton("GPU", onGpu))
    {
        use(Device::GPU);
    }
    ImGui::EndDisabled();
    if (isOnGpu())
    {
        const unsigned long long behind = mGpuBalls.getStepsBehind();
        ImGui::Text("GPU, drawing %llu %s behind", behind, behind == 1 ? "step" : "steps");
    }
    else
    {
        ImGui::Text("CPU step: %.2f ms", mCpuStepMS);
    }
    drawSettings();
}

void BallDemo::drawSettings()
{
    const gpu::BallStats& stats = isOnGpu() ? mGpuBalls.getStats() : mCpuBalls.getStats();
    ImGui::Text("Contacts: %u balls, %u walls", stats.ballContacts, stats.wallContacts);
    ImGui::SliderInt("Ball count", &mCount, MIN_BALLS, MAX_BALLS, "%d", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_AlwaysClamp);
    ImGui::SliderInt("Iterations", &mSettings.iterations, 1, gpu::kMaxIterations, "%d", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SliderFloat("Ball bounce", &mSettings.restitution, 0.0f, 1.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    if (ImGui::Button("Respawn balls"))
    {
        spawn();
    }
    CORE_ASSERT(mCount >= MIN_BALLS && mCount <= MAX_BALLS);
    CORE_ASSERT(mSettings.iterations >= 1 && mSettings.iterations <= gpu::kMaxIterations);
}
