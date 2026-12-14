#include "uniformGrid.h"
#include <algorithm>
#include <cmath>

#include "core/Assert.h"

using namespace cyclone;

// Most cells per point. Points spread far apart would need a huge, mostly empty grid, so past this the
// cells get bigger instead.
static const int kMaxCellsPerPoint = 4;
static const int kMinMaxCells = 4096;

// How build() splits its work across threads: a few jobs per thread, so one
// that finishes early can take another, but none smaller than this many points
static const int kJobsPerThread = 4;
static const int kMinPointsPerJob = 1024;

// Most per-chunk layer counts build() keeps. Each chunk counts its points in
// every layer, so a grid with a huge number of layers gets fewer chunks.
static const int kMaxChunkLayerCounts = 1 << 20;

// Most times build() makes the cells a quarter wider; far more than any spread of points needs
static const int kMaxCellGrowths = 400;

int UniformGrid::cellOf(const Vector3& point) const
{
    // Clamped so rounding at the far edge can't step outside the grid; close pairs still land in neighbouring
    // cells.
    const int x = std::min(std::max((int)((point.x - m_origin.x) / m_cellSize), 0), m_dimX - 1);
    const int y = std::min(std::max((int)((point.y - m_origin.y) / m_cellSize), 0), m_dimY - 1);
    const int z = std::min(std::max((int)((point.z - m_origin.z) / m_cellSize), 0), m_dimZ - 1);
    return x + m_dimX * (y + m_dimY * z);
}

void UniformGrid::runJobs(int jobCount, const std::function<void(int)>& job) const
{
    if (!CORE_ASSERT(jobCount >= 0) || !CORE_ASSERT(job != nullptr))
    {
        return;
    }
    if (m_threadPool != nullptr)
    {
        m_threadPool->run(jobCount, job);
        return;
    }
    for (int j = 0; j < jobCount; j++)
    {
        job(j);
    }
}

int UniformGrid::chunkBegin(int chunk) const
{
    return (int)((long long)m_count * chunk / m_chunkCount);
}

void UniformGrid::build(const Vector3* points, int count, real cellSize, ThreadPool* threadPool)
{
    if (!CORE_ASSERT(count >= 0) || !CORE_ASSERT(points != nullptr || count == 0))
    {
        return;
    }
    m_points = points;
    m_count = count;
    m_threadPool = threadPool;
    m_cellSize = (cellSize > 0) ? cellSize : (real)1;

    // The points are split into chunks of neighbouring indices, one job each
    m_chunkCount = 1;
    if (threadPool != nullptr)
    {
        m_chunkCount = std::max(1, std::min(threadPool->getThreadCount() * kJobsPerThread, count / kMinPointsPerJob));
    }
    fitAroundPoints();

    // Points are sorted by cell in two passes that split across threads, first by layer and then by cell. Pass 1
    // works out each chunk's cells and counts its points per layer.
    const int cellCount = getCellCount();
    const int layerCount = getLayerCount();
    m_chunkCount = std::min(m_chunkCount, std::max(1, kMaxChunkLayerCounts / layerCount));
    m_pointCell.resize(count);
    m_chunkLayerCount.assign((size_t)m_chunkCount * layerCount, 0);
    runJobs(m_chunkCount, [this](int chunk) { countLayers(chunk); });
    placeLayers();

    // Each chunk drops its points into their layer's slots, in index order
    m_pointsByLayer.resize(count);
    runJobs(m_chunkCount, [this](int chunk) { sortByLayer(chunk); });

    // Pass 2: each layer counts its points per cell and drops them into their slots. Layers don't overlap, so
    // they run at the same time.
    m_cellStart.resize(cellCount + 1);
    m_writeCursor.resize(cellCount);
    m_sortedIndex.resize(count);
    m_sortedPoint.resize(count);
    m_layerJobCount = threadPool != nullptr ? std::min(layerCount, threadPool->getThreadCount() * kJobsPerThread) : 1;
    runJobs(m_layerJobCount, [this](int job) { sortLayers(job); });
    m_cellStart[cellCount] = count;
    m_points = nullptr;
    m_threadPool = nullptr;
}

void UniformGrid::findBounds(int chunk)
{
    const int begin = chunkBegin(chunk);
    const int end = chunkBegin(chunk + 1);
    if (!CORE_ASSERT(begin < end) || !CORE_ASSERT(end <= m_count))
    {
        return;
    }
    Vector3 min = m_points[begin];
    Vector3 max = m_points[begin];
    for (int i = begin + 1; i < end; i++)
    {
        const Vector3& point = m_points[i];
        min = Vector3(std::min(min.x, point.x), std::min(min.y, point.y), std::min(min.z, point.z));
        max = Vector3(std::max(max.x, point.x), std::max(max.y, point.y), std::max(max.z, point.z));
    }
    m_chunkMin[chunk] = min;
    m_chunkMax[chunk] = max;
}

void UniformGrid::fitAroundPoints()
{
    // Each chunk finds its own bounds, then they're combined
    Vector3 min(0, 0, 0);
    Vector3 max(0, 0, 0);
    m_chunkMin.resize(m_chunkCount);
    m_chunkMax.resize(m_chunkCount);
    if (m_count > 0)
    {
        runJobs(m_chunkCount, [this](int chunk) { findBounds(chunk); });
        min = m_chunkMin[0];
        max = m_chunkMax[0];
    }
    for (int chunk = 1; chunk < m_chunkCount && m_count > 0; chunk++)
    {
        const Vector3& low = m_chunkMin[chunk];
        const Vector3& high = m_chunkMax[chunk];
        min = Vector3(std::min(min.x, low.x), std::min(min.y, low.y), std::min(min.z, low.z));
        max = Vector3(std::max(max.x, high.x), std::max(max.y, high.y), std::max(max.z, high.z));
    }
    m_origin = min;
    chooseCellSize(max - min);
    CORE_ASSERT(m_cellSize > 0);
    CORE_ASSERT(getCellCount() > 0);
}

void UniformGrid::chooseCellSize(const Vector3& extent)
{
    // One cell finds every pair, just slowly. It's all there is when a point blew up to infinity or NaN, since then
    // no cell size can fit them.
    m_dimX = m_dimY = m_dimZ = 1;
    if (!std::isfinite(extent.x + extent.y + extent.z))
    {
        return;
    }

    // Grow the cells until the grid has few enough of them. Cells bigger than
    // the interaction distance are still correct, just more points to check.
    const double maxCells = std::max(m_count * kMaxCellsPerPoint, kMinMaxCells);
    for (int i = 0; i < kMaxCellGrowths; i++)
    {
        const double cellsX = std::floor(extent.x / m_cellSize) + 1;
        const double cellsY = std::floor(extent.y / m_cellSize) + 1;
        const double cellsZ = std::floor(extent.z / m_cellSize) + 1;
        if (cellsX * cellsY * cellsZ <= maxCells)
        {
            m_dimX = (int)cellsX;
            m_dimY = (int)cellsY;
            m_dimZ = (int)cellsZ;
            break;
        }
        m_cellSize *= (real)1.25;
    }
    CORE_ASSERT(m_dimX > 0 && m_dimY > 0 && m_dimZ > 0);
    CORE_ASSERT(std::isfinite(m_cellSize));
}

void UniformGrid::countLayers(int chunk)
{
    if (!CORE_ASSERT(chunk >= 0 && chunk < m_chunkCount))
    {
        return;
    }
    const int cellsPerLayer = getCellsPerLayer();
    int* layerCounts = &m_chunkLayerCount[(size_t)chunk * getLayerCount()];
    const int end = chunkBegin(chunk + 1);
    CORE_ASSERT(end <= m_count);
    for (int i = chunkBegin(chunk); i < end; i++)
    {
        const int cell = cellOf(m_points[i]);
        m_pointCell[i] = cell;
        layerCounts[cell / cellsPerLayer]++;
    }
}

void UniformGrid::placeLayers()
{
    // Running totals of those counts, layer by layer then chunk by chunk,
    // give where each layer's points start, and where in that each chunk's go
    const int layerCount = getLayerCount();
    CORE_ASSERT(m_chunkLayerCount.size() == (size_t)m_chunkCount * layerCount);
    m_layerStart.resize(layerCount + 1);
    int running = 0;
    for (int layer = 0; layer < layerCount; layer++)
    {
        m_layerStart[layer] = running;
        for (int chunk = 0; chunk < m_chunkCount; chunk++)
        {
            int& chunkLayer = m_chunkLayerCount[(size_t)chunk * layerCount + layer];
            const int pointsHere = chunkLayer;
            chunkLayer = running; // Now where this chunk's next point in this layer goes
            running += pointsHere;
        }
    }
    m_layerStart[layerCount] = running;
    CORE_ASSERT(running == m_count);
}

void UniformGrid::sortByLayer(int chunk)
{
    if (!CORE_ASSERT(chunk >= 0 && chunk < m_chunkCount) || !CORE_ASSERT(m_pointsByLayer.size() == (size_t)m_count))
    {
        return;
    }
    const int cellsPerLayer = getCellsPerLayer();
    int* layerCursor = &m_chunkLayerCount[(size_t)chunk * getLayerCount()];
    const int end = chunkBegin(chunk + 1);
    for (int i = chunkBegin(chunk); i < end; i++)
    {
        m_pointsByLayer[layerCursor[m_pointCell[i] / cellsPerLayer]++] = i;
    }
}

void UniformGrid::sortLayers(int job)
{
    if (!CORE_ASSERT(job >= 0 && job < m_layerJobCount))
    {
        return;
    }
    const int layerCount = getLayerCount();
    const int firstLayer = (int)((long long)layerCount * job / m_layerJobCount);
    const int lastLayer = (int)((long long)layerCount * (job + 1) / m_layerJobCount);
    CORE_ASSERT(lastLayer <= layerCount);
    for (int layer = firstLayer; layer < lastLayer; layer++)
    {
        sortLayer(layer);
    }
}

void UniformGrid::sortLayer(int layer)
{
    const int cellsPerLayer = getCellsPerLayer();
    const int firstCell = layer * cellsPerLayer;
    const int begin = m_layerStart[layer];
    const int end = m_layerStart[layer + 1];
    CORE_ASSERT(begin <= end && end <= m_count);
    int* cellStart = &m_cellStart[firstCell];
    int* writeCursor = &m_writeCursor[firstCell];
    std::fill(cellStart, cellStart + cellsPerLayer, 0);
    for (int k = begin; k < end; k++)
    {
        cellStart[m_pointCell[m_pointsByLayer[k]] - firstCell]++;
    }

    // Turn the counts into where each cell's points start
    int cellRunning = begin;
    for (int c = 0; c < cellsPerLayer; c++)
    {
        const int pointsHere = cellStart[c];
        cellStart[c] = cellRunning;
        writeCursor[c] = cellRunning;
        cellRunning += pointsHere;
    }
    CORE_ASSERT(cellRunning == end);

    for (int k = begin; k < end; k++)
    {
        const int i = m_pointsByLayer[k];
        const int slot = m_writeCursor[m_pointCell[i]]++;
        m_sortedIndex[slot] = i;
        m_sortedPoint[slot] = m_points[i];
    }
}
