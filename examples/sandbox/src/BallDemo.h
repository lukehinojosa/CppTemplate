#pragma once

#include <random>
#include <vector>
#include <gpu/BallSimulation.h>

#include "Feature.h"

// Thousands of balls in a box, simulated on the CPU or in compute shaders on the GPU
class BallDemo : public Feature
{
public:
    BallDemo();
    ~BallDemo() override;
    void onFixedUpdate(double dt) override;
    void onUpdate() override;
    void onDraw3D(Vector3 sunDirection) override;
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

    Mesh mMesh{};
    Material mMaterial{};
    int mSunLocation = -1;
    int mRangeLocation = -1;
    std::vector<Matrix> mTransforms;
};
