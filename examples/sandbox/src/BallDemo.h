#pragma once

#include <random>
#include <vector>
#include <engine/Mesh.h>
#include <engine/Shader.h>
#include <gpu/BallSimulation.h>

#include "Feature.h"

// Thousands of balls in a box, simulated on the CPU or in compute shaders on the GPU
class BallDemo : public Feature
{
public:
    BallDemo();
    void onFixedUpdate(double dt) override;
    void onUpdate() override;
    void onDraw3D(engine::Vector3 sunDirection) override;
    void onGui() override;

private:
    enum class Device
    {
        CPU,
        GPU
    };

    void spawn();
    // One ball's radius and starting speed
    void addBall(int index, int perRow, float spacing);
    void startOnGpu();
    void use(Device device);
    [[nodiscard]] bool isOnGpu() const;
    [[nodiscard]] bool copyToGpu();
    const std::vector<gpu::Float4>& getSpheres() const;
    void fillTransforms();
    void drawSettings();

    gpu::Context mGpu;
    gpu::CpuBallSimulation mCpuBalls;
    gpu::GpuBallSimulation mGpuBalls;
    gpu::BallSettings mSettings;
    Device mWanted = Device::GPU;
    bool mGpuInitDone = false;
    int mCount = 8000;
    double mCpuStepMS = 0.0;
    std::mt19937 mRandom;
    std::vector<gpu::Float4> mNewSpheres;
    std::vector<gpu::Float4> mNewVelocities;

    engine::Shader mShader;
    engine::Mesh mMesh;
    std::vector<engine::Matrix> mTransforms;
};
